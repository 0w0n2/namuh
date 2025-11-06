import time
from typing import Optional


class ActionScissors:
    def __init__(
        self,
        arm_device,
        robot_id: Optional[str] = None,
        arm_lock=None,
        config: Optional[dict] = None,
    ):
        self.arm = arm_device
        self.robot_id = (robot_id or "robot_left").lower()
        self._arm_lock = arm_lock
        self.config = config or {}

    def _mirror(self, angles):
        res = []
        for a in angles:
            try:
                ai = int(a)
            except Exception:
                ai = 0
            ai = max(0, min(180, 180 - ai))
            res.append(ai)
        return res

    def _write6(self, arr, t):
        if self._arm_lock is not None:
            self._arm_lock.acquire()
        try:
            self.arm.Arm_serial_servo_write6_array(arr, t)
        finally:
            try:
                if self._arm_lock is not None:
                    self._arm_lock.release()
            except Exception:
                pass

    def run(self, cancel_event=None) -> str:
        try:
            left = [90, 0, 90, 90, 180, 180]
            arr = left if self.robot_id == "robot_left" else self._mirror(left)
            if cancel_event is not None and cancel_event.is_set():
                return "scissors_cancelled"
            t = int(self.config.get("gesture_time_ms", 600))
            self._write6(arr, t)
            time.sleep(max(0.0, t / 1000.0))
            return "scissors_completed"
        except Exception as e:
            return f"error:{e}"
