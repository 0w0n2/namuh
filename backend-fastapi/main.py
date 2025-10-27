import logging

import uvicorn
from fastapi import FastAPI
from fastapi.openapi.utils import get_openapi

from app.controllers import ControllerConfig
from app.core.containers import Container
from app.middlewares import MiddlewareConfig


def setup_openapi(app: FastAPI):
    def custom_openapi():
        if app.openapi_schema:
            return app.openapi_schema

        openapi_schema = get_openapi(
            title="Oily AI API",
            version="1.0.0",
            description="Oily 프로젝트 FastAPI API 문서",
            routes=app.routes,
        )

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

    MiddlewareConfig.configure_middlewares(app)

    for router in ControllerConfig.get_all_routers():
        app.include_router(router)

    setup_openapi(app)

    return app


app = create_app()

if __name__ == "__main__":
    uvicorn.run("main:app", host="0.0.0.0", port=8000, reload=True)
