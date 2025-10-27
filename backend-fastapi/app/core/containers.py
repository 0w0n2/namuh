import logging

from dependency_injector import containers, providers

from app.core.load_settings import load_settings
from app.services.health_service_impl import HealthServiceImpl


class Container(containers.DeclarativeContainer):
    wiring_config = containers.WiringConfiguration(
        modules=[
            "app.controllers.health_controller",
        ]
    )
    config = providers.Configuration()
    settings = providers.Singleton(load_settings)
    logger = providers.Singleton(logging.getLogger, name="oily fastapi")

    # Services
    health_service = providers.Singleton(HealthServiceImpl, logger=logger)


if __name__ == "__main__":
    container = Container()
    container.wire(modules=[__name__])
    service = container.repository_service()
