import logging

import uvicorn
from fastapi import FastAPI
from fastapi.openapi.utils import get_openapi

from app.controllers import ControllerConfig
from app.core.containers import Container
from app.middlewares import MiddlewareConfig


def setup_openapi(app: FastAPI, security_config):
    def custom_openapi():
        if app.openapi_schema:
            return app.openapi_schema

        openapi_schema = get_openapi(
            title="Oily AI API",
            version="1.0.0",
            description="Oily 프로젝트 FastAPI API 문서",
            routes=app.routes,
        )

        if "components" not in openapi_schema:
            openapi_schema["components"] = {}

        openapi_schema["components"]["securitySchemes"] = {
            "BearerAuth": {
                "type": "http",
                "scheme": "Bearer",
                "bearerFormat": "JWT",
                "description": "JWT 토큰을 입력하세요.",
            }
        }

        for path, path_item in openapi_schema.get("paths", {}).items():
            for method in list(path_item.keys()):
                if not security_config.is_auth_excluded_path(path, method.upper()):
                    path_item[method]["security"] = [{"BearerAuth": []}]

        app.openapi_schema = openapi_schema
        return app.openapi_schema

    app.openapi_schema = None
    app.openapi = custom_openapi


def create_app() -> FastAPI:
    logging.basicConfig(
        level=logging.INFO,
        format="%(asctime)s - %(name)s - %(levelname)s - %(message)s",
    )

    container = Container()

    app = FastAPI(
        title="Oily AI API",
        description="Oily 프로젝트 FastAPI API 문서",
    )

    app.container = container

    security_config = container.security_config()

    MiddlewareConfig.configure_middlewares(app)

    for router in ControllerConfig.get_all_routers():
        app.include_router(router)

    setup_openapi(app, security_config)

    return app


app = create_app()

if __name__ == "__main__":
    uvicorn.run("main:app", host="0.0.0.0", port=8000, reload=True)
