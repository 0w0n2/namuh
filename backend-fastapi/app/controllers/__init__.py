from fastapi import APIRouter

from .health_controller import health_controller


class ControllerConfig:
    @staticmethod
    def get_all_routers():
        return [
            health_controller(),
        ]
