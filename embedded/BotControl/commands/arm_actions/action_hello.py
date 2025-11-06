import time
from typing import Optional
from .action_base import ActionBase


class ActionHello(ActionBase):
    def __init__(
        self,
        arm_device,
        robot_id: Optional[str] = None,
        arm_lock=None,
        config: Optional[dict] = None,
    ):
        super().__init__(
            arm_device, robot_id=robot_id, arm_lock=arm_lock, config=config
        )

    def run(self, cancel_event=None) -> str:
        try:
            # 기본 타이밍
            frame_ms = int(self.config.get("hello_frame_ms", 600))
            settle_ms = int(self.config.get("hello_settle_ms", 100))

            if self.robot_id_lower == "robot_right":
                # 오른팔: 지정된 4 프레임 시퀀스
                seq = [
                    [180, 130, 20, 60, 185, 30],
                    [180, 80, 5, 60, 185, 145],
                    [180, 90, 5, 55, 185, 115],
                    [180, 124, 20, 40, 185, 15],
                ]
                for keyframe in seq:
                    if cancel_event is not None and cancel_event.is_set():
                        return "hello_cancelled"
                    self.write6(keyframe, frame_ms)
                    time.sleep(max(0.0, frame_ms / 1000.0))
                    if settle_ms > 0:
                        time.sleep(settle_ms / 1000.0)
                return "hello_completed"
            else:
                # 왼팔: 뉴트럴 자세로 이동
                neutral = [90, 90, 90, 90, 90, 90]
                if cancel_event is not None and cancel_event.is_set():
                    return "hello_cancelled"
                self.write6(neutral, max(600, frame_ms))
                time.sleep(max(0.0, max(600, frame_ms) / 1000.0))
                return "hello_completed"
        except Exception as e:
            return f"error:{e}"
