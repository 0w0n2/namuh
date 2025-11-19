import threading
import time
import os
from typing import Callable, Optional, Tuple
import cv2 as cv
from . import PID


class FaceTrackingController:
    """
    얼굴을 검출하고 양쪽 팔을 움직여 따라가도록 제어하는 페이스 트래킹 컨트롤러.

    - 단일 카메라 사용 (오른쪽 팔에 장착)
    - 양팔 제어: 왼팔/오른팔 모두 움직임 (S1, S4만 사용)
    - 기본 위치: 왼팔 [90,90,0,60,90,90], 오른팔 [90,90,0,60,90,90] (S1,S5 반전)
    - 범위 벗어남: 5초 후 초기 위치 복귀 (2000ms)
    - 얼굴 재인식 시 즉시 추적 재개

    콜백 시그니처: callback(event: dict)
    이벤트 예시: {
        "type": "face_tracking", "detected": bool, "bbox": {x,y,w,h}?,
        "joints_left": [s1..s6], "joints_right": [s1..s6], "ts": "..."
    }
    """

    def __init__(
        self,
        arm_device_left,  # 왼팔 Arm_Lib.Arm_Device()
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

        # 기본 위치 (중앙을 바라보는 자세)
        self._default_left = [90, 90, 0, 60, 90, 90]
        self._default_right = [90, 90, 0, 60, 90, 90]  # S1, S5는 명령 시 반전

        # PID 및 타깃 상태값 (S1: 상하, S4: 좌우)
        self._target_s1 = 90  # 상하 (공통)
        self._target_s4 = 60  # 좌우 (공통)
        # 공용 PID 구현 사용
        self._pid_x = PID.PositionalPID(0.25, 0.1, 0.05)  # 좌우 (S4)
        self._pid_y = PID.PositionalPID(0.25, 0.1, 0.05)  # 상하 (S1)

        # 범위 벗어남 타이머
        self._out_of_range_start: Optional[float] = None
        self._in_reset_mode = False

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

    def set_arm_io_locks(self, lock_left: threading.Lock, lock_right: threading.Lock):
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

    def _is_out_of_range(self) -> bool:
        """현재 관절 각도가 작동 가능 범위를 벗어났는지 확인"""
        # S1: 30~150도, S4: 10~170도 정도로 제한 (안전 범위)
        if not (30 <= self._target_s1 <= 150):
            return True
        if not (10 <= self._target_s4 <= 170):
            return True
        return False

    def _reset_to_default(self, time_ms: int = 2000):
        """양팔을 기본 위치로 복귀"""
        try:
            # 왼팔
            joints_left = list(self._default_left)
            if self._arm_lock_left is not None:
                with self._arm_lock_left:
                    self._arm_left.Arm_serial_servo_write6_array(joints_left, time_ms)
            else:
                self._arm_left.Arm_serial_servo_write6_array(joints_left, time_ms)

            # 오른팔 (S1, S5 반전)
            joints_right = list(self._default_right)
            joints_right[0] = 180 - joints_right[0]  # S1 반전
            joints_right[4] = 180 - joints_right[4]  # S5 반전
            if self._arm_lock_right is not None:
                with self._arm_lock_right:
                    self._arm_right.Arm_serial_servo_write6_array(joints_right, time_ms)
            else:
                self._arm_right.Arm_serial_servo_write6_array(joints_right, time_ms)

            # 타겟 값도 기본값으로 초기화
            self._target_s1 = self._default_left[0]
            self._target_s4 = self._default_left[3]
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

            # 초기 위치로 이동
            self._reset_to_default(time_ms=2000)

            last_emit = 0.0
            last_cmd = 0.0
            last_s1: Optional[int] = None
            last_s4: Optional[int] = None
            min_cmd_interval = 0.15  # 초 단위. 서보 명령 빈도를 제한
            min_angle_delta = 1  # 도(degree) 단위. 미세 조정은 무시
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
                now = time.time()

                if len(faces) > 0:
                    x, y, w, h = max(faces, key=lambda f: f[2] * f[3])
                    if w >= 10 and h >= 10:
                        bbox = (int(x), int(y), int(w), int(h))

                        # 얼굴 인식 시 리셋 모드 해제 및 타이머 초기화
                        self._in_reset_mode = False
                        self._out_of_range_start = None

                        # 얼굴 중심 좌표
                        cx = x + w / 2.0
                        cy = y + h / 2.0

                        # 중심 주변 데드존(dead zone)
                        dead_x = (260, 380)
                        dead_y = (180, 300)

                        # X축 → S4 (좌우) 갱신
                        if not (dead_x[0] <= cx <= dead_x[1]):
                            self._pid_x.SystemOutput = cx
                            self._pid_x.SetStepSignal(320)
                            self._pid_x.SetInertiaTime(0.01, 0.1)
                            target_valuex = int(1500 + self._pid_x.SystemOutput)
                            self._target_s4 = int((target_valuex - 500) / 10)
                            self._target_s4 = max(0, min(180, self._target_s4))

                        # Y축 → S1 (상하) 갱신
                        if not (dead_y[0] <= cy <= dead_y[1]):
                            self._pid_y.SystemOutput = cy
                            self._pid_y.SetStepSignal(240)
                            self._pid_y.SetInertiaTime(0.01, 0.1)
                            target_valuey = int(1500 + self._pid_y.SystemOutput)
                            self._target_s1 = int((target_valuey - 500) / 10)
                            self._target_s1 = max(0, min(180, self._target_s1))

                        # 범위 체크
                        if self._is_out_of_range():
                            if self._out_of_range_start is None:
                                self._out_of_range_start = now
                            elif (
                                now - self._out_of_range_start
                            ) >= 5.0 and not self._in_reset_mode:
                                # 5초 경과 → 초기 위치로 복귀
                                self._in_reset_mode = True
                                self._reset_to_default(time_ms=2000)
                                self._out_of_range_start = None
                        else:
                            self._out_of_range_start = None

                        # 양팔 관절 구성: S1(상하), S4(좌우)만 변경, 나머지는 기본값
                        joints_left = list(self._default_left)
                        joints_left[0] = self._target_s1  # S1
                        joints_left[3] = self._target_s4  # S4

                        joints_right = list(self._default_right)
                        joints_right[0] = 180 - self._target_s1  # S1 반전
                        joints_right[3] = self._target_s4  # S4 동일
                        joints_right[4] = 180 - self._default_right[4]  # S5 반전

                        # 서보 명령에 레이트 리밋 적용
                        now_cmd = time.time()
                        s1 = int(self._target_s1)
                        s4 = int(self._target_s4)
                        should_send = False
                        if last_s1 is None or last_s4 is None:
                            should_send = True
                        else:
                            if (
                                abs(s1 - last_s1) >= min_angle_delta
                                or abs(s4 - last_s4) >= min_angle_delta
                            ):
                                should_send = True

                        if (
                            should_send
                            and (now_cmd - last_cmd) >= min_cmd_interval
                            and not self._in_reset_mode
                        ):
                            try:
                                # 왼팔 제어
                                if self._arm_lock_left is not None:
                                    with self._arm_lock_left:
                                        self._arm_left.Arm_serial_servo_write6_array(
                                            joints_left, 500
                                        )
                                else:
                                    self._arm_left.Arm_serial_servo_write6_array(
                                        joints_left, 500
                                    )

                                # 오른팔 제어
                                if self._arm_lock_right is not None:
                                    with self._arm_lock_right:
                                        self._arm_right.Arm_serial_servo_write6_array(
                                            joints_right, 500
                                        )
                                else:
                                    self._arm_right.Arm_serial_servo_write6_array(
                                        joints_right, 500
                                    )
                            except Exception:
                                pass
                            last_cmd = now_cmd
                            last_s1 = s1
                            last_s4 = s4
                else:
                    joints_left = None
                    joints_right = None

                if (now - last_emit) >= interval_s:
                    payload = {
                        "type": "face_tracking",
                        "status": "running",
                        "detected": bbox is not None,
                    }
                    if bbox is not None:
                        x, y, w, h = bbox
                        payload["bbox"] = {"x": x, "y": y, "w": w, "h": h}
                    if joints_left is not None and joints_right is not None:
                        payload["joints_left"] = [int(j) for j in joints_left]
                        payload["joints_right"] = [int(j) for j in joints_right]
                    self._emit(payload)
                    last_emit = now

                time.sleep(0.01)
        finally:
            try:
                cap.release()
            except Exception:
                pass
