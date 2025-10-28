from ..health_service import HealthService
from ...core.base_response import BaseResponse


class HealthServiceImpl(HealthService):
    def __init__(self, logger):
        self.logger = logger

    def check_health(self) -> dict:
        self.logger.info("Health check requested")
        return BaseResponse.success_response(
            message="서비스가 정상적으로 작동 중입니다.",
            data={"status": "healthy"},
        ).model_dump()
