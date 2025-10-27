import logging

from dependency_injector.wiring import Provide
from fastapi import Request
from starlette.middleware.base import BaseHTTPMiddleware

from app.core.containers import Container
from app.core.error_response import ErrorCode, ErrorResponse
from app.security.security_config import SecurityConfig

from ..services.auth_service import AuthService


class JWTMiddleware(BaseHTTPMiddleware):
    def __init__(
        self,
        app,
        auth_service: AuthService = Provide[Container.auth_service],
        logger: logging.Logger = Provide[Container.logger],
        security_config: SecurityConfig = Provide[Container.security_config],
    ):
        super().__init__(app)
        self.auth_service = auth_service
        self.logger = logger
        self.security_config = security_config

    async def dispatch(self, request: Request, call_next):
        if request.method == "OPTIONS":
            return await call_next(request)

        if self.security_config.is_auth_excluded_path(request.url.path, request.method):
            return await call_next(request)

        auth_header = request.headers.get("Authorization")
        if not auth_header or not auth_header.startswith("Bearer "):
            self.logger.error("Authorization header missing or invalid")
            raise ErrorResponse.create_http_exception(error_code=ErrorCode.UNAUTHORIZED)

        token = auth_header[7:].strip()
        if not token:
            self.logger.error("Bearer token is missing")
            raise ErrorResponse.create_http_exception(
                error_code=ErrorCode.INVALID_TOKEN
            )

        try:
            member = self.auth_service.validate_jwt_token(token)
            if not member:
                self.logger.error("Invalid JWT token")
                raise ErrorResponse.create_http_exception(
                    error_code=ErrorCode.INVALID_TOKEN
                )

            request.state.current_member = member
        except Exception as e:
            if hasattr(e, "status_code") and hasattr(e, "detail"):
                raise
            self.logger.error(f"Error validating JWT token: {e}")
            raise ErrorResponse.create_http_exception(
                error_code=ErrorCode.INVALID_TOKEN
            )

        response = await call_next(request)
        return response
