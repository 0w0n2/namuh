from abc import ABC, abstractmethod


class MQTTService(ABC):
    @abstractmethod
    async def publish_message(self, payload: str, topic: str = "buriburi") -> bool:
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
