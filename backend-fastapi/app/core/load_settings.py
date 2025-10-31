import os

from dotenv import load_dotenv
from pydantic import Field, ValidationError
from pydantic_settings import BaseSettings


class Settings(BaseSettings):
    app_name: str = Field(default="Oily AI API", description="애플리케이션 이름")
    profile: str = Field(default="local", description="실행 환경")

    cors_allow_origins: str = Field(
        default="", description="CORS 허용 오리진 (쉼표로 구분)"
    )

    @property
    def cors_allow_origins_list(self) -> list[str]:
        if not self.cors_allow_origins:
            return []
        return [
            origin.strip()
            for origin in self.cors_allow_origins.split(",")
            if origin.strip()
        ]

    jwt_secret_key: str = Field(..., description="JWT Secret Key")
    jwt_algorithm: str = Field(..., description="JWT 알고리즘")

    version: str = Field(default="v1", description="API 버전")
    docs_url: str = Field(default="docs", description="Swagger UI 문서 경로")
    redoc_url: str = Field(default="redoc", description="ReDoc 문서 경로")
    openapi_url: str = Field(default="openapi.json", description="OpenAPI 스키마 경로")

    gms_api_key: str = Field(..., description="SSAFY GMS API Key")
    gms_api_url: str = Field(..., description="SSAFY GMS API URL")

    model_config = {
        "env_file": ".env",
        "env_file_encoding": "utf-8",
        "env_prefix": "APP_",
        "extra": "ignore",
    }


def load_settings() -> Settings:
    try:
        load_dotenv(override=False)

        profile = os.getenv("APP_PROFILE", "local").lower()

        prof_env_file = f".env.{profile}"
        if os.path.exists(prof_env_file):
            load_dotenv(prof_env_file, override=True)

        return Settings()
    except ValidationError as e:
        raise e


if __name__ == "__main__":
    settings = load_settings()
    print("=== Settings Loaded ===")
    print("App Name:", settings.app_name)
    print("Profile:", settings.profile)
    print("CORS Allow Origins:", settings.cors_allow_origins_list)
    print("JWT Algorithm:", settings.jwt_algorithm)
    print("Docs URL:", settings.docs_url)
    print("ReDoc URL:", settings.redoc_url)
    print("OpenAPI URL:", settings.openapi_url)
    print("GMS API Key:", settings.gms_api_key)
    print("GMS API URL:", settings.gms_api_url)
    print("=== Settings Loaded ===")
