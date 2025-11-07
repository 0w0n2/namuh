import time
from typing import Optional, Dict, Any, List
from .action_base import ActionBase


class ActionGoodMorning(ActionBase):
    """"굿모닝" 제스처: 팔을 앞으로 올려 가볍게 스트레칭 후 손목을 살짝 흔듭니다.

    - 브로드캐스트 시 좌/우가 동시에 수행되면 양팔 스트레칭처럼 보입니다.
    - 좌/우 팔 차이는 mirror_s1_s5로 처리합니다.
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
            move_ms = int(self.config.get("gm_move_ms", 1000))
            overlap_ms = int(self.config.get("gm_overlap_ms", 140))
            wave_ms = int(self.config.get("gm_wave_ms", 380))
            wave_overlap = int(self.config.get("gm_wave_overlap_ms", 100))
            wave_repeat = int(self.config.get("gm_wave_repeat", 2))

            # 왼팔 기준: 팔을 앞으로 들어 올린 포즈
            left_up = [90, 90, 60, 30, 90, 30]
            # 손목 흔들기(wrist S6) 포즈들
            left_wrist_a = [90, 90, 60, 30, 90, 100]
            left_wrist_b = [90, 90, 60, 30, 90, 50]

            def pick(p: List[int]) -> List[int]:
                return p if self.robot_id_lower == "robot_left" else self.mirror_s1_s5(p)

            # 1) 팔 들어올리기 (오버랩으로 다음 동작과 연결)
            if not self.write6_with_overlap(pick(left_up), move_ms, overlap_ms, cancel_event):
                return "good_morning_cancelled"

            # 2) 손목 흔들기 반복
            for _ in range(max(1, wave_repeat)):
                if not self.write6_with_overlap(pick(left_wrist_a), wave_ms, wave_overlap, cancel_event):
                    return "good_morning_cancelled"
                if not self.write6_with_overlap(pick(left_wrist_b), wave_ms, wave_overlap, cancel_event):
                    return "good_morning_cancelled"

            # 3) 뉴트럴 복귀
            neutral = self.neutral_pose()
            self.write6_reliable(neutral, move_ms)
            if not self.sleep_interruptible(move_ms / 1000.0, cancel_event):
                return "good_morning_cancelled"
            return "good_morning_completed"
        except Exception as e:
            return f"error:{e}"
