from ..stt_tts_service import SttTtsService
from ...utils.openai_util import OpenAIUtil
from typing import Optional
import io


class SttTtsServiceImpl(SttTtsService):
    def __init__(self, settings, logger):
        self.settings = settings
        self.logger = logger
        self.openai_util = OpenAIUtil(
            api_url=getattr(settings, "gms_api_url", None),
            api_key=getattr(settings, "gms_api_key", None),
        )

    async def speech_to_text(
        self, audio_data: bytes, filename: str = "audio.webm"
    ) -> str:
        self.logger.info("Speech-to-Text requested")
        result = await self.openai_util.stt(audio_data)
        return result

    async def text_to_speech(self, text: str, voice: Optional[str] = None) -> bytes:
        self.logger.info("Text-to-Speech requested")
        audio_data = await self.openai_util.tts(text=text, voice=voice or "alloy")
        return audio_data
