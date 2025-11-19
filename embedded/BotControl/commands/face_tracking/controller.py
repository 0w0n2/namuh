import threading
import time
import os
from typing import Callable, Optional, Tuple
import cv2 as cv
from . import PID


class FaceTrackingController:
    """
    얼굴을 검출하고 팔을 움직여 따라가도록 제어하는 페이스 트래킹 컨트롤러.

    단일 카메라(오른팔 장착)로 양팔 제어:
    - 기본 위치: 양팔 모두 [90,90,0,60,90,90] (중앙 바라봄)
    - S1(상하), S4(좌우)만 움직임
    - 왼팔/오른팔 반전 고려 (왼팔 S1=180-각도, 오른팔 S1=각도)
    - 범위 벗어나면 5초 후 초기 위치 복귀
    """

    def __init__(
        self,
        arm_device,  # Arm_Lib.Arm_Device()
        camera_index: int = 0,
        update_interval_ms: int = 200,
        robot_id: Optional[str] = None,
    ):
        self._arm = arm_device
        self._camera_index = camera_index
        self._update_interval_ms = max(50, update_interval_ms)
        self._thread: Optional[threading.Thread] = None
        self._stop_event = threading.Event()
        self._lock = threading.Lock()
        self._arm_lock: Optional[threading.Lock] = None
        self._callback: Optional[Callable[[dict], None]] = None
        self._robot_id = (robot_id or "robot_left").lower()

        # 기본 위치 및 추적 상태
        self._base_pose = [90, 90, 0, 60, 90, 90]
        self._target_s1 = 90  # 상하
        self._target_s4 = 60  # 좌우
        
        # 범위 제한 (작동 가능 범위)
        self._s1_min = 30
        self._s1_max = 150
        self._s4_min = 20
        self._s4_max = 100
        
        # 범위 벗어남 타이머
        self._out_of_range_start: Optional[float] = None
        self._return_delay_s = 5.0
        
        # PID 제어기
        self._pid_s1 = PID.PositionalPID(0.3, 0.1, 0.05)
        self._pid_s4 = PID.PositionalPID(0.3, 0.1, 0.05)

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

    def set_arm_io_lock(self, lock: threading.Lock):
        """컴포넌트 간 Arm_Lib 접근을 직렬화하기 위해 공유 Arm I/O 락을 주입합니다."""
        self._arm_lock = lock

    def _move_to_base_position(self):
        """기본 위치로 이동 (양팔 모두 중앙 바라봄)"""
        try:
            if self._arm_lock is not None:
                with self._arm_lock:
                    self._arm.Arm_serial_servo_write6_array(self._base_pose, 2000)
            else:
                self._arm.Arm_serial_servo_write6_array(self._base_pose, 2000)
            time.sleep(2.0)
            # 타겟 값을 기본 위치로 리셋
            self._target_s1 = 90
            self._target_s4 = 60
        except Exception:
            pass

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
        # 오른팔만 카메라 사용, 왼팔은 즉시 종료 (follow 모드로 전환)
        if self._robot_id == "robot_left":
            # 왼팔은 face tracking 실행하지 않음 (오른팔 joint 구독해서 follow)
            self._emit({
                "type": "face_tracking",
                "status": "info",
                "message": "left_arm_waits_for_right_arm_follow",
            })
            return
        
        # 오른팔만 카메라 검색 및 추적 수행
        # 사용 가능한 첫 번째 카메라 자동 검색 (0~10 범위)
        cap = None
        working_index = -1
        for idx in range(11):
            test_cap = cv.VideoCapture(idx)
            if test_cap.isOpened():
                cap = test_cap
                working_index = idx
                break
            test_cap.release()
        
        try:
            if cap is None or not cap.isOpened():
                self._emit({
                    "type": "face_tracking",
                    "status": "error",
                    "error": "no_camera_available",
                })
                return
            
            # 사용 중인 카메라 인덱스 로그 (콜백으로 알림)
            self._emit({
                "type": "face_tracking",
                "status": "info",
                "message": f"using_camera_index_{working_index}",
            })
            
            # 초기 위치로 이동
            self._move_to_base_position()
            
            last_emit = 0.0
            last_cmd = 0.0
            last_s1: Optional[int] = None
            last_s4: Optional[int] = None
            min_cmd_interval = 0.15
            min_angle_delta = 2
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
                if len(faces) > 0:
                    x, y, w, h = max(faces, key=lambda f: f[2] * f[3])
                    if w >= 10 and h >= 10:
                        bbox = (int(x), int(y), int(w), int(h))
                        cx = x + w / 2.0
                        cy = y + h / 2.0

                        # 얼굴 감지 시 범위 벗어남 타이머 리셋
                        self._out_of_range_start = None

                        # 데드존
                        dead_x = (280, 360)
                        dead_y = (200, 280)

                        # S4 (좌우) 업데이트
                        if not (dead_x[0] <= cx <= dead_x[1]):
                            self._pid_s4.SystemOutput = cx
                            self._pid_s4.SetStepSignal(320)
                            self._pid_s4.SetInertiaTime(0.01, 0.1)
                            target_value = int(1500 + self._pid_s4.SystemOutput)
                            self._target_s4 = int((target_value - 500) / 10)
                            self._target_s4 = max(self._s4_min, min(self._s4_max, self._target_s4))

                        # S1 (상하) 업데이트
                        if not (dead_y[0] <= cy <= dead_y[1]):
                            self._pid_s1.SystemOutput = cy
                            self._pid_s1.SetStepSignal(240)
                            self._pid_s1.SetInertiaTime(0.01, 0.1)
                            target_value = int(1500 + self._pid_s1.SystemOutput)
                            self._target_s1 = int((target_value - 500) / 10)
                            self._target_s1 = max(self._s1_min, min(self._s1_max, self._target_s1))

                        # 양팔 조인트 구성 (왼팔 반전 적용)
                        joints_left = [
                            180 - self._target_s1,  # 왼팔 S1 반전
                            90,
                            0,
                            self._target_s4,
                            90,
                            90,
                        ]
                        joints_right = [
                            self._target_s1,  # 오른팔 S1 그대로
                            90,
                            0,
                            self._target_s4,
                            90,
                            90,
                        ]

                        # 서보 명령 전송
                        now_cmd = time.time()
                        s1_val = int(self._target_s1)
                        s4_val = int(self._target_s4)
                        should_send = False
                        if last_s1 is None or last_s4 is None:
                            should_send = True
                        else:
                            if (abs(s1_val - last_s1) >= min_angle_delta or 
                                abs(s4_val - last_s4) >= min_angle_delta):
                                should_send = True
                        
                        if should_send and (now_cmd - last_cmd) >= min_cmd_interval:
                            try:
                                # 로봇 ID에 따라 적절한 조인트 사용
                                joints = joints_left if self._robot_id == "robot_left" else joints_right
                                if self._arm_lock is not None:
                                    with self._arm_lock:
                                        self._arm.Arm_serial_servo_write6_array(joints, 500)
                                else:
                                    self._arm.Arm_serial_servo_write6_array(joints, 500)
                            except Exception:
                                pass
                            last_cmd = now_cmd
                            last_s1 = s1_val
                            last_s4 = s4_val
                else:
                    # 얼굴 미감지 시 범위 벗어남 타이머 시작/체크
                    if self._out_of_range_start is None:
                        self._out_of_range_start = time.time()
                    elif (time.time() - self._out_of_range_start) >= self._return_delay_s:
                        # 5초 경과 시 초기 위치 복귀
                        self._move_to_base_position()
                        self._out_of_range_start = None
                        last_s1 = None
                        last_s4 = None
                    joints = None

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
                    if joints is not None:
                        payload["joints"] = [int(j) for j in joints]
                    self._emit(payload)
                    last_emit = now

                time.sleep(0.01)
        finally:
            try:
                cap.release()
            except Exception:
                pass
