from fastapi import APIRouter

from .health_controller import health_controller
from .stt_tts_controller import stt_tts_controller


class ControllerConfig:
    @staticmethod
    def get_all_routers():
        return [
            health_controller(),
            stt_tts_controller(),
        ]
