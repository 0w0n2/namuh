from .action_base import ActionBase


class ActionRock(ActionBase):
    def run(self, cancel_event=None) -> str:
        try:
            # 왼팔/오른팔 서로 다른 각도 (오른팔은 지정된 각도 사용)
            left_angles = [180, 0, 90, 90, 180, 180]
            right_angles = [0, 0, 90, 90, 0, 0]
            angles = (
                left_angles if self.robot_id_lower == "robot_left" else right_angles
            )
            if cancel_event is not None and cancel_event.is_set():
                return "rock_cancelled"
            t = int(self.config.get("gesture_time_ms", 600))
            self.write6(angles, t)
            import time as _t

            _t.sleep(max(0.0, t / 1000.0))
            return "rock_completed"
        except Exception as e:
            return f"error:{e}"
