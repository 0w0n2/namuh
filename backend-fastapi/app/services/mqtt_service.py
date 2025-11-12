from abc import ABC, abstractmethod
from app.schemas.mqtt_dto import MQTTPublishRequest


class MQTTService(ABC):
    @abstractmethod
    async def publish_message(self, request:MQTTPublishRequest) -> bool:
        pass

    @abstractmethod
    async def subscribe_topic(self, topic: str) -> bool:
        pass

    @abstractmethod
    async def unsubscribe_topic(self, topic: str) -> bool:
        pass

    @abstractmethod
    async def is_connected(self) -> bool:
        pass
