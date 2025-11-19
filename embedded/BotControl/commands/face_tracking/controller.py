import threading
import time
import os
from typing import Callable, Optional, Tuple
import cv2 as cv
from . import PID


class FaceTrackingController:
    """
    얼굴을 검출하고 양팔을 동시에 움직여 따라가도록 제어하는 페이스 트래킹 컨트롤러.
    
    - 카메라는 오른쪽 팔에 장착 (단일 카메라)
    - 왼팔/오른팔 모두 제어 (미러링 적용)
    - 기본 위치: [90, 90, 0, 60, 90, 90] - 몸체 중앙을 대각선으로 바라봄
    - 움직이는 관절: 1번(상하), 4번(좌우)만 제어
    - 범위 벗어나면 5초 후 초기 위치 복귀
    - 얼굴 재검출 시 즉시 추적 재개

    콜백 시그니처: callback(event: dict)
    이벤트 예시: {
        "type": "face_tracking", "detected": bool, "bbox": {x,y,w,h}?,
        "joints_left": [s1..s6], "joints_right": [s1..s6], "ts": "..."
    }
    """

    def __init__(
        self,
        arm_device_left,   # 왼팔 Arm_Lib.Arm_Device()
        arm_device_right,  # 오른팔 Arm_Lib.Arm_Device()
        camera_index: int = 0,
        update_interval_ms: int = 200,
    ):
        self._arm_left = arm_device_left
        self._arm_right = arm_device_right
        self._camera_index = camera_index
        self._update_interval_ms = max(50, update_interval_ms)
        self._thread: Optional[threading.Thread] = None
        self._stop_event = threading.Event()
        self._lock = threading.Lock()
        # 외부에서 Arm I/O 공유 락을 주입(setter)할 수 있습니다. 미제공 시 내부 락 사용.
        self._arm_lock_left: Optional[threading.Lock] = None
        self._arm_lock_right: Optional[threading.Lock] = None
        self._callback: Optional[Callable[[dict], None]] = None

        # 기본 위치 (몸체 중앙을 대각선으로 바라봄)
        self._default_pose = [90, 90, 0, 60, 90, 90]
        
        # PID 및 타깃 상태값 (1번 상하, 4번 좌우만 제어)
        self._target_joint1 = 90  # 상하 (S1)
        self._target_joint4 = 60  # 좌우 (S4)
        
        # PID 제어기 (공용 PID 구현 사용)
        self._pid_y = PID.PositionalPID(0.3, 0.08, 0.06)  # 상하 (Y축 -> Joint1)
        self._pid_x = PID.PositionalPID(0.3, 0.08, 0.06)  # 좌우 (X축 -> Joint4)
        
        # 범위 벗어남 타이머
        self._out_of_range_start: Optional[float] = None
        self._out_of_range_timeout = 5.0  # 5초

        # 이 컨트롤러와 같은 폴더의 캐스케이드를 우선 로드하고, 없으면 cv2 기본 경로 사용
        local_dir = os.path.dirname(os.path.abspath(__file__))
        local_cascade = os.path.join(local_dir, "haarcascade_frontalface_default.xml")
        if os.path.isfile(local_cascade):
            self._face_cascade = cv.CascadeClassifier(local_cascade)
        else:
            self._face_cascade = cv.CascadeClassifier(
                cv.data.haarcascades + "haarcascade_frontalface_default.xml"
            )

    def set_callback(self, callback: Callable[[dict], None]):
        self._callback = callback

    def set_arm_io_lock(self, lock_left: threading.Lock, lock_right: threading.Lock):
        """컴포넌트 간 Arm_Lib 접근을 직렬화하기 위해 공유 Arm I/O 락을 주입합니다."""
        self._arm_lock_left = lock_left
        self._arm_lock_right = lock_right

    def start(self) -> bool:
        with self._lock:
            if self._thread and self._thread.is_alive():
                return False
            self._stop_event.clear()
            self._thread = threading.Thread(
                target=self._run, name="FaceTrackingThread", daemon=True
            )
            self._thread.start()
            return True

    def stop(self) -> bool:
        with self._lock:
            if not self._thread:
                return False
            self._stop_event.set()
        if self._thread:
            self._thread.join(timeout=2.0)
        with self._lock:
            self._thread = None
        return True

    def is_running(self) -> bool:
        return self._thread is not None and self._thread.is_alive()

    def _emit(self, event: dict):
        cb = self._callback
        if cb:
            try:
                cb(event)
            except Exception:
                pass

    def _run(self):
        cap = cv.VideoCapture(self._camera_index)
        try:
            if not cap.isOpened():
                self._emit(
                    {
                        "type": "face_tracking",
                        "status": "error",
                        "error": "camera_open_failed",
                    }
                )
                return
            
            # 초기 위치로 설정
            self._reset_to_default_pose()
            
            last_emit = 0.0
            last_cmd = 0.0
            last_joint1: Optional[int] = None
            last_joint4: Optional[int] = None
            min_cmd_interval = 0.12  # 초 단위. 서보 명령 빈도 제한
            min_angle_delta = 2  # 도(degree) 단위. 미세 조정 무시
            interval_s = self._update_interval_ms / 1000.0

            while not self._stop_event.is_set():
                ok, frame = cap.read()
                if not ok:
                    time.sleep(0.02)
                    continue
                    
                frame = cv.resize(frame, (640, 480))
                gray = cv.cvtColor(frame, cv.COLOR_BGR2GRAY)
                faces = self._face_cascade.detectMultiScale(
                    gray, scaleFactor=1.3, minNeighbors=5
                )

                bbox: Optional[Tuple[int, int, int, int]] = None
                joints_left = None
                joints_right = None
                
                if len(faces) > 0:
                    # 가장 큰 얼굴 선택
                    x, y, w, h = max(faces, key=lambda f: f[2] * f[3])
                    if w >= 10 and h >= 10:
                        bbox = (int(x), int(y), int(w), int(h))
                        # 얼굴 중심 좌표
                        cx = x + w / 2.0
                        cy = y + h / 2.0

                        # 얼굴 감지되면 즉시 추적 재개 (타이머 리셋)
                        self._out_of_range_start = None

                        # 데드존(중앙 영역에서는 미세 조정 안 함)
                        dead_x = (280, 360)
                        dead_y = (200, 280)

                        # Y축 (상하, Joint1) PID 갱신
                        if not (dead_y[0] <= cy <= dead_y[1]):
                            self._pid_y.SystemOutput = cy
                            self._pid_y.SetStepSignal(240)  # 화면 중앙 Y
                            self._pid_y.SetInertiaTime(0.01, 0.1)
                            # PID 출력을 각도로 변환 (0~180 범위)
                            target_angle1 = int(90 - (self._pid_y.SystemOutput / 10.0))
                            self._target_joint1 = max(30, min(150, target_angle1))

                        # X축 (좌우, Joint4) PID 갱신
                        if not (dead_x[0] <= cx <= dead_x[1]):
                            self._pid_x.SystemOutput = cx
                            self._pid_x.SetStepSignal(320)  # 화면 중앙 X
                            self._pid_x.SetInertiaTime(0.01, 0.1)
                            # PID 출력을 각도로 변환 (0~180 범위)
                            target_angle4 = int(60 + (self._pid_x.SystemOutput / 15.0))
                            self._target_joint4 = max(20, min(100, target_angle4))

                        # 관절 각도 범위 체크 (작동 가능 범위)
                        in_range = (30 <= self._target_joint1 <= 150) and (20 <= self._target_joint4 <= 100)
                        
                        if not in_range:
                            # 범위 벗어남 타이머 시작
                            if self._out_of_range_start is None:
                                self._out_of_range_start = time.time()
                            elif (time.time() - self._out_of_range_start) >= self._out_of_range_timeout:
                                # 5초 경과 -> 초기 위치 복귀
                                self._reset_to_default_pose()
                                self._out_of_range_start = None
                                continue
                        
                        # 오른팔 관절 각도 (기준)
                        joints_right = [
                            self._target_joint1,
                            self._default_pose[1],
                            self._default_pose[2],
                            self._target_joint4,
                            self._default_pose[4],
                            self._default_pose[5],
                        ]
                        
                        # 왼팔 관절 각도 (S1, S5 미러링 적용)
                        joints_left = [
                            180 - self._target_joint1,  # S1 미러링
                            self._default_pose[1],
                            self._default_pose[2],
                            self._target_joint4,
                            180 - self._default_pose[4],  # S5 미러링
                            self._default_pose[5],
                        ]
                        
                        # 서보 명령 전송 (레이트 리밋 및 미세 변경 필터링)
                        now_cmd = time.time()
                        j1 = int(self._target_joint1)
                        j4 = int(self._target_joint4)
                        
                        should_send = False
                        if last_joint1 is None or last_joint4 is None:
                            should_send = True
                        else:
                            if (abs(j1 - last_joint1) >= min_angle_delta or 
                                abs(j4 - last_joint4) >= min_angle_delta):
                                should_send = True
                        
                        if should_send and (now_cmd - last_cmd) >= min_cmd_interval:
                            self._send_joints(joints_left, joints_right, 400)
                            last_cmd = now_cmd
                            last_joint1 = j1
                            last_joint4 = j4
                else:
                    # 얼굴 미검출
                    if self._out_of_range_start is None:
                        self._out_of_range_start = time.time()
                    elif (time.time() - self._out_of_range_start) >= self._out_of_range_timeout:
                        # 5초 동안 얼굴 없으면 초기 위치 복귀
                        self._reset_to_default_pose()
                        self._out_of_range_start = None

                # 상태 이벤트 발행
                now = time.time()
                if (now - last_emit) >= interval_s:
                    payload = {
                        "type": "face_tracking",
                        "status": "running",
                        "detected": bbox is not None,
                    }
                    if bbox is not None:
                        x, y, w, h = bbox
                        payload["bbox"] = {"x": x, "y": y, "w": w, "h": h}
                    if joints_left is not None:
                        payload["joints_left"] = [int(j) for j in joints_left]
                    if joints_right is not None:
                        payload["joints_right"] = [int(j) for j in joints_right]
                    self._emit(payload)
                    last_emit = now

                time.sleep(0.01)
        finally:
            try:
                cap.release()
            except Exception:
                pass
    
    def _reset_to_default_pose(self):
        """양팔을 기본 위치로 복귀 (90, 90, 0, 60, 90, 90)"""
        try:
            # 왼팔: S1, S5 미러링 적용
            pose_left = [
                180 - self._default_pose[0],  # 90 -> 90 (미러링)
                self._default_pose[1],
                self._default_pose[2],
                self._default_pose[3],
                180 - self._default_pose[4],  # 90 -> 90 (미러링)
                self._default_pose[5],
            ]
            # 오른팔: 그대로
            pose_right = list(self._default_pose)
            
            self._send_joints(pose_left, pose_right, 2000)
            
            # 타깃 값도 기본으로 리셋
            self._target_joint1 = 90
            self._target_joint4 = 60
        except Exception:
            pass
    
    def _send_joints(self, joints_left, joints_right, time_ms):
        """양팔에 관절 각도 명령 전송"""
        try:
            # 왼팔 전송
            if self._arm_left is not None:
                if self._arm_lock_left is not None:
                    with self._arm_lock_left:
                        self._arm_left.Arm_serial_servo_write6_array(joints_left, time_ms)
                else:
                    self._arm_left.Arm_serial_servo_write6_array(joints_left, time_ms)
        except Exception:
            pass
        
        try:
            # 오른팔 전송
            if self._arm_right is not None:
                if self._arm_lock_right is not None:
                    with self._arm_lock_right:
                        self._arm_right.Arm_serial_servo_write6_array(joints_right, time_ms)
                else:
                    self._arm_right.Arm_serial_servo_write6_array(joints_right, time_ms)
        except Exception:
            pass
