import time
import threading
from typing import Optional, Dict, Any
from .action_base import ActionBase


class ActionHeart(ActionBase):
    def __init__(
        self,
        arm_device,
        robot_id: Optional[str] = None,
        arm_lock: Optional[threading.Lock] = None,
        config: Optional[Dict[str, Any]] = None,
    ):
        super().__init__(
            arm_device, robot_id=robot_id, arm_lock=arm_lock, config=config
        )

    def run(self, cancel_event=None) -> str:
        """'하트' 제스처 수행 (로봇 좌/우에 따라 약간 다르게 동작) 후 상태 문자열 반환.

        - robot_left: 왼팔 기준의 미러 포즈
        - robot_right: 오른팔 기준의 미러 포즈
        - 그 외/미지정: 공통 기본 포즈

        cancel_event 가 설정되면 즉시 중단하고 'heart_cancelled' 반환.
        """
        try:
            # 사용자 제공 왼팔 하트 동작 3단계 각도(순서대로 수행)
            # S1..S6: [0,115,40,20,90,0] -> [0,50,55,20,90,0] -> [0,50,25,0,90,0]
            left_poses = [
                [0, 115, 40, 20, 90, 0],
                [0, 50, 55, 20, 90, 0],
                [0, 50, 25, 0, 90, 0],
            ]

            poses = (
                [self.mirror_s1_s5(p) for p in left_poses]
                if self.robot_id_lower == "robot_right"
                else left_poses
            )

            neutral = self.neutral_pose()
            # 타이밍 파라미터(환경변수 제거, config 기반)
            move_ms = int(self._config.get("heart_move_ms", 1200))
            overlap_ms = int(
                self._config.get("heart_overlap_ms", 120)
            )  # 프레임 연결을 위한 오버랩 시간
            hold_between_s = float(
                self._config.get("heart_hold_between_s", 0.0)
            )  # 기본 0으로 끊김 최소화
            hold_final_s = float(self._config.get("heart_hold_final_s", 0.2))
            hold_neutral_s = float(
                self._config.get("heart_hold_neutral_s", max(0.0, move_ms / 1000.0))
            )

            # 단계별 수행 (오버랩으로 부드럽게 연결)
            for i, pose in enumerate(poses):
                is_last = i == len(poses) - 1
                if not is_last:
                    if not self.write6_with_overlap(
                        pose, move_ms, overlap_ms, cancel_event
                    ):
                        return "heart_cancelled"
                    if hold_between_s > 0:
                        if not self.sleep_interruptible(hold_between_s, cancel_event):
                            return "heart_cancelled"
                else:
                    # 마지막 프레임은 전체 시간을 기다려 완주
                    self.write6_reliable(pose, move_ms)
                    if not self.sleep_interruptible(move_ms / 1000.0, cancel_event):
                        return "heart_cancelled"

            # 마지막 잠깐 유지
            if not self.sleep_interruptible(hold_final_s, cancel_event):
                return "heart_cancelled"

            # 복귀: 뉴트럴 포즈 (완주 대기)
            self.write6_reliable(neutral, move_ms)
            if not self.sleep_interruptible(hold_neutral_s, cancel_event):
                return "heart_cancelled"
        except Exception:
            # 하드웨어가 없더라도 상위 흐름을 막지 않음
            pass

        return "heart_completed"
