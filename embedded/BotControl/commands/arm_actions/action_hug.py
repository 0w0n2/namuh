import time
import threading
from typing import Optional, Dict, Any
from .action_base import ActionBase


class ActionHug(ActionBase):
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
        """포옹 동작: 왼팔 기준 시퀀스에 맞춰 수행하고, 오른팔은 좌우 미러로 수행.

        시퀀스(왼팔 기준):
          1) 팔 벌리기: [90,90,85,65,90,30]
          2) 끌어안기1: [90,85,65,65,90,30]
          3) 끌어안기2: [90,65,60,80,90,30]
          4) 토닥토닥 x2 반복: [90,65,60,55,90,120] <-> [90,65,60,70,90,30]
          5) 뉴트럴 복귀
        """
        try:
            neutral = [90, 150, 20, 20, 90, 30]

            # 왼팔 기준 포즈들
            left_open = [90, 90, 85, 65, 90, 30]
            left_close1 = [90, 85, 65, 65, 90, 30]
            left_close2 = [90, 65, 60, 80, 90, 30]
            left_pat_a = [90, 65, 60, 55, 90, 120]
            left_pat_b = [90, 65, 60, 70, 90, 30]

            def mirror_for_right(p: list) -> list:
                # 좌우 미러: S1(베이스), S5(손목 yaw)만 180 - v (90은 그대로)
                return self.mirror_s1_s5(p)

            if self.robot_id_lower == "robot_right":
                open_pose = mirror_for_right(left_open)
                close1 = mirror_for_right(left_close1)
                close2 = mirror_for_right(left_close2)
                pat_a = mirror_for_right(left_pat_a)
                pat_b = mirror_for_right(left_pat_b)
            else:
                open_pose = left_open
                close1 = left_close1
                close2 = left_close2
                pat_a = left_pat_a
                pat_b = left_pat_b

            # 타이밍 (config 기반, 없으면 기본)
            move_ms = int(self._config.get("hug_move_ms", 1100))
            overlap_ms = int(self._config.get("hug_overlap_ms", 120))
            hold_between_s = float(self._config.get("hug_hold_between_s", 0.0))
            pat_ms = int(self._config.get("hug_pat_ms", 450))
            pat_overlap_ms = int(self._config.get("hug_pat_overlap_ms", 80))
            pat_hold_s = float(self._config.get("hug_pat_hold_s", 0.10))
            pat_repeat = int(self._config.get("hug_pat_repeat", 2))
            back_ms = int(self._config.get("hug_back_ms", 1200))

            # 1) 팔 벌리기 (완주 대기)
            self.write6_reliable(open_pose, move_ms)
            if not self.sleep_interruptible(max(0.0, move_ms / 1000.0), cancel_event):
                return "hug_cancelled"

            # 2) 끌어안기 (오버랩으로 부드럽게 연결)
            if not self.write6_with_overlap(close1, move_ms, overlap_ms, cancel_event):
                return "hug_cancelled"
            if hold_between_s > 0:
                if not self.sleep_interruptible(hold_between_s, cancel_event):
                    return "hug_cancelled"
            # 마지막 단계는 완주
            self.write6_reliable(close2, move_ms)
            if not self.sleep_interruptible(max(0.0, move_ms / 1000.0), cancel_event):
                return "hug_cancelled"

            # 3) 토닥토닥 반복 (오버랩 사용)
            for _ in range(max(1, pat_repeat)):
                if not self.write6_with_overlap(
                    pat_a, pat_ms, pat_overlap_ms, cancel_event
                ):
                    return "hug_cancelled"
                if pat_hold_s > 0 and not self.sleep_interruptible(
                    pat_hold_s, cancel_event
                ):
                    return "hug_cancelled"
                # 완주 대기 후 다음 프레임이 더 자연스러우면 아래 라인 변경 가능
                self.write6_reliable(pat_b, pat_ms)
                if not self.sleep_interruptible(
                    max(0.0, pat_ms / 1000.0), cancel_event
                ):
                    return "hug_cancelled"
                if pat_hold_s > 0 and not self.sleep_interruptible(
                    pat_hold_s, cancel_event
                ):
                    return "hug_cancelled"

            # 4) 복귀(뉴트럴)
            self.write6_reliable(neutral, back_ms)
            if not self.sleep_interruptible(max(0.0, back_ms / 1000.0), cancel_event):
                return "hug_cancelled"
        except Exception:
            pass

        return "hug_completed"
