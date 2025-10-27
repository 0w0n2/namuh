import logging

from dependency_injector import containers, providers

from app.core.load_settings import load_settings
from app.services.health_service_impl import HealthServiceImpl
from app.security.security_config import SecurityConfig
from app.security.jwt_service_impl import JwtServiceImpl
from app.services.auth_service_impl import AuthServiceImpl


class Container(containers.DeclarativeContainer):
    wiring_config = containers.WiringConfiguration(
        modules=[
            "app.controllers.health_controller",
            "app.middlewares.jwt_middleware",
            "app.middlewares.logging_middleware",
        ]
    )
    config = providers.Configuration()
    settings = providers.Singleton(load_settings)
    logger = providers.Singleton(logging.getLogger, name="oily fastapi")

    # Services
    health_service = providers.Singleton(HealthServiceImpl, logger=logger)

    jwt_service = providers.Singleton(JwtServiceImpl, settings=settings)

    auth_service = providers.Singleton(
        AuthServiceImpl,
        jwt_service=jwt_service,
        logger=logger,
    )

    security_config = providers.Singleton(SecurityConfig)


if __name__ == "__main__":
    container = Container()
    container.wire(modules=[__name__])
    service = container.repository_service()
