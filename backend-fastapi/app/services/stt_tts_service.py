from abc import ABC, abstractmethod
from typing import Optional


class SttTtsService(ABC):
    @abstractmethod
    def speech_to_text(self, audio_data: bytes) -> str:
        pass

    @abstractmethod
    def text_to_speech(self, text: str, voice: Optional[str] = None) -> bytes:
        pass
