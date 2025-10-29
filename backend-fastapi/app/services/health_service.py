from abc import ABC, abstractmethod


class HealthService(ABC):
    @abstractmethod
    def check_health(self) -> dict:
        pass
