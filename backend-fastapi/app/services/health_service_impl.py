from ..core.error_response import (
    ErrorCode,
    ErrorResponse,
    SuccessMessage,
    SuccessResponse,
)
from .health_service import HealthService


class HealthServiceImpl(HealthService):
    def __init__(self, logger):
        self.logger = logger

    def check_health(self) -> dict:
        self.logger.info("Health check requested")
        return SuccessResponse.create_success_response(
            message=SuccessMessage.OPERATION_SUCCESSFUL
        )
