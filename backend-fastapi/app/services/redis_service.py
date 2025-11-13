from abc import ABC, abstractmethod
from typing import Any, Optional


class RedisService(ABC):

    @abstractmethod
    def set_value(self, key: str, value: Any) -> bool:
        pass

    @abstractmethod
    def get_value(self, key: str) -> Optional[Any]:
        pass

    @abstractmethod
    def delete(self, key: str) -> int:
        pass
