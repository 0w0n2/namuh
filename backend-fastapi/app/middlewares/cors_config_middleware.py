import json

from fastapi.middleware.cors import CORSMiddleware

from ..core.error_response import ErrorCode, ErrorResponse


class CORSConfigMiddleware(CORSMiddleware):
    def __init__(self, app, settings):
        origins = self.get_cors_origins(settings)
        allow_credentials = "*" not in origins

        super().__init__(
            app,
            allow_origins=origins,
            allow_credentials=allow_credentials,
            allow_methods=["*"],
            allow_headers=["*"],
        )

    @staticmethod
    def get_cors_origins(settings):
        profile = settings.profile.lower()
        origins = settings.cors_allow_origins_list or []

        if not origins and profile == "local":
            origins = ["*"]

        if profile == "runpod" and "*" in origins:
            raise ErrorResponse.create_http_exception(
                error_code=ErrorCode.INTERNAL_SERVER_ERROR,
                details={"message": "Runpod 환경에서는 CORS '*' 허용이 불가능합니다."},
            )

        if profile == "production" and "*" in origins:
            raise ErrorResponse.create_http_exception(
                error_code=ErrorCode.INTERNAL_SERVER_ERROR,
                details={
                    "message": "Production 환경에서는 CORS '*' 허용이 불가능합니다."
                },
            )

        return origins
