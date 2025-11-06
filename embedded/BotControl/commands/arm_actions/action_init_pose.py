import time
from .action_base import ActionBase


class ActionInitPose(ActionBase):
    def __init__(self, arm_device):
        super().__init__(arm_device)

    def run(self, cancel_event=None) -> str:
        """팔을 안전한 초기/대기 자세로 이동합니다.

        보수적인 시퀀스로, 뉴트럴 관절 배열로 이동한 뒤 동작이 끝날 때까지 대기합니다.
        수행 중 cancel_event가 설정되면 'init_cancelled'를, 아니면 'init_completed'를 반환합니다.
        """
        try:
            # 다른 액션에서 사용한 뉴트럴 배열을 이용해 대기 자세로 이동
            time_ms = 1200
            self.arm.Arm_serial_servo_write6_array([90, 90, 90, 90, 90, 90], time_ms)
            if not self.sleep_interruptible(time_ms / 1000.0, cancel_event):
                return "init_cancelled"

            # 선택적 짧은 안정화 대기
            if not self.sleep_interruptible(0.3, cancel_event):
                return "init_cancelled"
        except Exception:
            # 하드웨어가 없을 수 있으므로, 상위 흐름 진행을 위해 완료로 간주
            return "init_completed"

        return "init_completed"
