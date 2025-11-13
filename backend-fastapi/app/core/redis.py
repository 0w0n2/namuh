import redis
import json
from app.core.load_settings import Settings


class Redis:
    def __init__(self, settings: Settings) -> None:
        self.client = redis.Redis(
            host=settings.redis_host,
            port=settings.redis_port,
            password=settings.redis_password,
            decode_responses=True,
        )

    def get_client(self) -> redis.Redis:
        return self.client

    def ping(self) -> bool:
        return self.client.ping()

    def set_value(self, key: str, value):
        if isinstance(value, (dict, list)):
            value = json.dumps(value)

        return self.client.set(key, value)

    def get_value(self, key: str):
        value = self.client.get(key)
        if value is None:
            return None

        try:
            return json.loads(value)
        except json.JSONDecodeError:
            return value
        
    def delete(self, key: str):
        return self.client.delete(key)