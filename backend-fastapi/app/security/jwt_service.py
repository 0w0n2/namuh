from abc import ABC, abstractmethod


class JwtService(ABC):
    @abstractmethod
    def verify_token(self, token: str) -> dict | None:
        pass
