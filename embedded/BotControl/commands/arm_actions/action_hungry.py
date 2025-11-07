import time
from typing import Optional, Dict, Any, List
from .action_base import ActionBase


class ActionHungry(ActionBase):
    """"배고파" 제스처: 배를 가리키거나 문지르는 느낌의 짧은 동작.

    - 복부 근처로 팔을 당긴 뒤, S4(팔꿈치) 각도를 살짝 오가며 2회 문지르는 느낌을 냅니다.
    """

    def __init__(
        self,
        arm_device,
        robot_id: Optional[str] = None,
        arm_lock=None,
        config: Optional[Dict[str, Any]] = None,
    ):
        super().__init__(arm_device, robot_id=robot_id, arm_lock=arm_lock, config=config)

    def run(self, cancel_event=None) -> str:
        try:
            move_ms = int(self.config.get("hungry_move_ms", 900))
            overlap_ms = int(self.config.get("hungry_overlap_ms", 120))
            rub_ms = int(self.config.get("hungry_rub_ms", 320))
            rub_repeat = int(self.config.get("hungry_rub_repeat", 2))

            # 왼팔 기준: 복부 근처 포즈
            left_belly = [90, 120, 40, 90, 90, 60]
            # 문지르기: S4만 살짝 변화를 주는 두 포즈
            left_rub_a = [90, 120, 40, 80, 90, 60]
            left_rub_b = [90, 120, 40, 95, 90, 60]

            def pick(p: List[int]) -> List[int]:
                return p if self.robot_id_lower == "robot_left" else self.mirror_s1_s5(p)

            if not self.write6_with_overlap(pick(left_belly), move_ms, overlap_ms, cancel_event):
                return "hungry_cancelled"
            for _ in range(max(1, rub_repeat)):
                if not self.write6_with_overlap(pick(left_rub_a), rub_ms, 100, cancel_event):
                    return "hungry_cancelled"
                if not self.write6_with_overlap(pick(left_rub_b), rub_ms, 100, cancel_event):
                    return "hungry_cancelled"

            neutral = self.neutral_pose()
            self.write6_reliable(neutral, move_ms)
            if not self.sleep_interruptible(move_ms / 1000.0, cancel_event):
                return "hungry_cancelled"
            return "hungry_completed"
        except Exception as e:
            return f"error:{e}"
