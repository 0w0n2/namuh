from typing import Any, Optional
from app.core.redis import Redis
from app.core.load_settings import Settings
from app.services.redis_service import RedisService


class RedisServiceImpl(RedisService):

    def __init__(self, settings: Settings) -> None:
        self.redis = Redis(settings)

    def set_value(self, key: str, value: Any) -> bool:
        result = self.redis.set_value(key, value)
        return bool(result)

    def get_value(self, key: str) -> Optional[Any]:
        return self.redis.get_value(key)

    def delete(self, key: str) -> int:
        return self.redis.delete(key)
