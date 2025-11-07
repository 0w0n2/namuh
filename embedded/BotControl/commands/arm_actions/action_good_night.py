import time
from typing import Optional, Dict, Any, List
from .action_base import ActionBase


class ActionGoodNight(ActionBase):
    """"굿나잇" 제스처: 팔을 몸쪽으로 살짝 모으며 천천히 이완 후 뉴트럴로 복귀.

    - 부드러운 마무리를 위해 슬로우 무브와 짧은 유지 시간을 사용합니다.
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
            move_ms = int(self.config.get("gn_move_ms", 1300))
            overlap_ms = int(self.config.get("gn_overlap_ms", 140))
            hold_final_s = float(self.config.get("gn_hold_final_s", 0.25))

            # 왼팔 기준: 몸쪽으로 당기는 포즈
            left_curl1 = [90, 120, 50, 60, 90, 30]
            left_curl2 = [90, 135, 35, 65, 90, 30]

            def pick(p: List[int]) -> List[int]:
                return p if self.robot_id_lower == "robot_left" else self.mirror_s1_s5(p)

            # 서서히 몸쪽으로 (오버랩)
            if not self.write6_with_overlap(pick(left_curl1), move_ms, overlap_ms, cancel_event):
                return "good_night_cancelled"
            if not self.write6_with_overlap(pick(left_curl2), move_ms, overlap_ms, cancel_event):
                return "good_night_cancelled"

            # 잠깐 유지
            if hold_final_s > 0:
                if not self.sleep_interruptible(hold_final_s, cancel_event):
                    return "good_night_cancelled"

            # 복귀
            neutral = self.neutral_pose()
            self.write6_reliable(neutral, move_ms)
            if not self.sleep_interruptible(move_ms / 1000.0, cancel_event):
                return "good_night_cancelled"
            return "good_night_completed"
        except Exception as e:
            return f"error:{e}"
