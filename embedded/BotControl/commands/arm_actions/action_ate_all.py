import time
from typing import Optional, Dict, Any, List
from .action_base import ActionBase


class ActionAteAll(ActionBase):
    """"다 먹었어!" 제스처: 활짝 벌리며 가벼운 손목 제스처로 기쁨을 표현.

    - 브로드캐스트 시 양팔이 동시에 열려 축하하는 느낌을 줍니다.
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
            move_ms = int(self.config.get("ate_move_ms", 1000))
            overlap_ms = int(self.config.get("ate_overlap_ms", 120))
            wave_ms = int(self.config.get("ate_wave_ms", 300))
            wave_repeat = int(self.config.get("ate_wave_repeat", 2))

            # 왼팔 기준: 활짝 벌리는 포즈(허그 open 참고)
            left_open = [90, 90, 85, 65, 90, 30]
            # 손목 살짝 돌리기
            left_wrist_a = [90, 90, 85, 65, 90, 110]
            left_wrist_b = [90, 90, 85, 65, 90, 50]

            def pick(p: List[int]) -> List[int]:
                return p if self.robot_id_lower == "robot_left" else self.mirror_s1_s5(p)

            if not self.write6_with_overlap(pick(left_open), move_ms, overlap_ms, cancel_event):
                return "ate_all_cancelled"
            for _ in range(max(1, wave_repeat)):
                if not self.write6_with_overlap(pick(left_wrist_a), wave_ms, 100, cancel_event):
                    return "ate_all_cancelled"
                if not self.write6_with_overlap(pick(left_wrist_b), wave_ms, 100, cancel_event):
                    return "ate_all_cancelled"

            neutral = self.neutral_pose()
            self.write6_reliable(neutral, move_ms)
            if not self.sleep_interruptible(move_ms / 1000.0, cancel_event):
                return "ate_all_cancelled"
            return "ate_all_completed"
        except Exception as e:
            return f"error:{e}"
