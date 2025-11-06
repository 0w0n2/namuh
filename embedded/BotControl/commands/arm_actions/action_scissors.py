from .action_base import ActionBase


class ActionScissors(ActionBase):
    def run(self, cancel_event=None) -> str:
        try:
            # 왼/오 동일 각도 (미러링 없음)
            angles = [90, 0, 90, 90, 180, 180]
            if cancel_event is not None and cancel_event.is_set():
                return "scissors_cancelled"
            t = int(self.config.get("gesture_time_ms", 600))
            self.write6(angles, t)
            import time as _t

            _t.sleep(max(0.0, t / 1000.0))
            return "scissors_completed"
        except Exception as e:
            return f"error:{e}"
