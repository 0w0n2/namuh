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
            # 손 올리기 -> 손 모으기 -> 하트 모양 만들기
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
            # 최종 프레임 잠깐 유지(허용). 허그 동작과 비슷한 체감으로 0.2s 기본값.
            hold_final_s = float(self._config.get("heart_hold_final_s", 0.2))
            hold_neutral_s = float(
                self._config.get("heart_hold_neutral_s", max(0.0, move_ms / 1000.0))
            )

            # 단계별 수행 (완전 연속 전이): 모든 프레임과 복귀를 오버랩 스케줄링으로 연결
            # 너무 큰 오버랩 방지를 위해 유효 오버랩을 move_ms-10ms로 제한
            overlap_ms_eff = int(max(0, min(overlap_ms, max(0, move_ms - 10))))

            for i, pose in enumerate(poses):
                if not self.write6_with_overlap(
                    pose, move_ms, overlap_ms_eff, cancel_event
                ):
                    return "heart_cancelled"
                # 중간 프레임 사이에만 선택적 짧은 홀드 적용
                if hold_between_s > 0 and i < len(poses) - 1:
                    if not self.sleep_interruptible(hold_between_s, cancel_event):
                        return "heart_cancelled"

            # 마지막 포즈 잠깐 유지(옵션)
            if hold_final_s > 0:
                if not self.sleep_interruptible(hold_final_s, cancel_event):
                    return "heart_cancelled"

            # 복귀: 뉴트럴 포즈도 오버랩으로 바로 스케줄 → 남은 오버랩 시간만큼 마무리 대기
            if not self.write6_with_overlap(
                neutral, move_ms, overlap_ms_eff, cancel_event
            ):
                return "heart_cancelled"
            # 마지막 오버랩 잔여 시간(= overlap_ms_eff)만큼 완료 대기
            if not self.sleep_interruptible(overlap_ms_eff / 1000.0, cancel_event):
                return "heart_cancelled"
            # 필요 시 뉴트럴에서 추가로 잠깐 유지
            if hold_neutral_s > 0:
                if not self.sleep_interruptible(hold_neutral_s, cancel_event):
                    return "heart_cancelled"
        except Exception:
            # 하드웨어가 없더라도 상위 흐름을 막지 않음
            pass

        return "heart_completed"
