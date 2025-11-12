from ..tts_input_service import TTSInputService
from ...schemas.tts_enum import get_text_from_command
from typing import Optional
from app.utils.openai_util import OpenAIUtil
from app.core.load_settings import Settings
import base64


class TTSInputServiceImpl(TTSInputService):
    def __init__(self, settings: Settings):
        self.openai_util = OpenAIUtil(
            api_url=getattr(settings, "gms_api_url", None),
            api_key=getattr(settings, "gms_api_key", None),
        )

    def get_tts_input(self, command: str) -> Optional[str]:
        """
        init_pose일 때는 None 반환 (TTS 입력 없음)
        """
        if command == "init_pose":
            return None
        
        tts_text = get_text_from_command(command)
        print(tts_text)
        audio_bytes = self.openai_util.tts(tts_text)

        # Base64 문자열로 변환
        encoded_audio = base64.b64encode(audio_bytes).decode("utf-8")
        print(encoded_audio)

        return
