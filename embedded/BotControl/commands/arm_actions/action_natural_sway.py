"""
자연스러운 움직임(Natural Sway) 액션
아무 행동이 없을 때 자연스러운 미세한 움직임을 보여줍니다.
"""

import random
import threading
import time
from typing import Optional


class ActionNaturalSway:
    """자연스러운 움직임을 백그라운드에서 실행하는 클래스."""

    def __init__(
        self,
        arm_device,
        robot_id: Optional[str] = None,
        arm_lock: Optional[threading.Lock] = None,
        config: Optional[dict] = None,
        send_callback=None,
    ):
        self.arm = arm_device
        self.robot_id = robot_id or "robot_left"
        self._arm_lock = arm_lock or threading.Lock()
        self.config = config or {}
        self._send_callback = send_callback

        # 설정 값 로드
        self.interval_min_s = float(self.config.get("natural_sway_interval_min_s", 3.0))
        self.interval_max_s = float(self.config.get("natural_sway_interval_max_s", 8.0))
        self.move_ms = int(self.config.get("natural_sway_move_ms", 2000))
        self.hold_s = float(self.config.get("natural_sway_hold_s", 2.0))

        # 관절 각도 범위 (왼팔 기준)
        ranges_config = self.config.get("natural_sway_ranges", {})
        self.ranges = {
            1: ranges_config.get("s1", [80, 100]),
            2: ranges_config.get("s2", [140, 160]),
            3: ranges_config.get("s3", [15, 25]),
            4: ranges_config.get("s4", [15, 25]),
            5: ranges_config.get("s5", [80, 100]),
            6: ranges_config.get("s6", [25, 35]),
        }

        # 백그라운드 스레드 관리
        self._thread: Optional[threading.Thread] = None
        self._stop_event = threading.Event()
        self._is_running = False

    def _get_random_angles(self) -> list:
        """설정된 범위 내에서 랜덤한 관절 각도를 생성합니다."""
        angles = []
        for i in range(1, 7):
            min_angle, max_angle = self.ranges[i]
            # 오른팔인 경우 S1, S5는 반전 적용
            if self.robot_id == "robot_right" and i in (1, 5):
                # 180에서 반전
                angle = random.randint(min_angle, max_angle)
                angle = 180 - angle
            else:
                angle = random.randint(min_angle, max_angle)
            angles.append(angle)
        return angles

    def _move_to_pose(self, angles: list) -> bool:
        """지정된 각도로 팔을 이동시킵니다."""
        try:
            with self._arm_lock:
                self.arm.Arm_serial_servo_write6_array(angles, self.move_ms)
            return True
        except Exception as e:
            if self._send_callback:
                self._send_callback(
                    {
                        "type": "error",
                        "robot_id": self.robot_id,
                        "action": "natural_sway",
                        "error": str(e),
                    }
                )
            return False

    def _sway_loop(self):
        """자연스러운 움직임을 반복 실행하는 루프."""
        while not self._stop_event.is_set():
            # 다음 움직임까지의 랜덤 대기 시간
            wait_time = random.uniform(self.interval_min_s, self.interval_max_s)

            # 대기 중 중단 이벤트 확인
            if self._stop_event.wait(timeout=wait_time):
                break

            # 랜덤 포즈 생성 및 이동
            angles = self._get_random_angles()
            if not self._move_to_pose(angles):
                continue

            # 이동 시간 대기
            if self._stop_event.wait(timeout=self.move_ms / 1000.0):
                break

            # 포즈 유지 시간
            if self._stop_event.wait(timeout=self.hold_s):
                break

        self._is_running = False

    def start(self) -> str:
        """자연스러운 움직임을 시작합니다."""
        if self._is_running:
            return "already_running"

        self._stop_event.clear()
        self._is_running = True

        self._thread = threading.Thread(
            target=self._sway_loop, name=f"NaturalSway-{self.robot_id}", daemon=True
        )
        self._thread.start()

        if self._send_callback:
            self._send_callback(
                {
                    "type": "progress",
                    "robot_id": self.robot_id,
                    "action": "natural_sway",
                    "status": "started",
                }
            )

        return "started"

    def stop(self) -> str:
        """자연스러운 움직임을 중지합니다."""
        if not self._is_running:
            return "not_running"

        self._stop_event.set()

        if self._thread and self._thread.is_alive():
            self._thread.join(timeout=2.0)

        self._is_running = False
        self._thread = None

        if self._send_callback:
            self._send_callback(
                {
                    "type": "progress",
                    "robot_id": self.robot_id,
                    "action": "natural_sway",
                    "status": "stopped",
                }
            )

        return "stopped"

    def is_running(self) -> bool:
        """자연스러운 움직임이 실행 중인지 확인합니다."""
        return self._is_running
