from .action_base import ActionBase


class ActionScissors(ActionBase):
    def run(self, cancel_event=None) -> str:
        try:
            # 좌/우 분기:
            #  - 왼팔: S5=180
            #  - 오른팔: S5=0 (그 외 동일)
            left_angles = [90, 0, 90, 90, 180, 180]
            right_angles = [90, 0, 90, 90, 0, 180]
            angles = left_angles if self.robot_id_lower == "robot_left" else right_angles
            if cancel_event is not None and cancel_event.is_set():
                return "scissors_cancelled"
            t = int(self.config.get("gesture_time_ms", 600))
            self.write6(angles, t)
            import time as _t
            _t.sleep(max(0.0, t / 1000.0))
            return "scissors_completed"
        except Exception as e:
            return f"error:{e}"
