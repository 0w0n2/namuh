import asyncio
import base64
import json
from random import random
from ..stt_tts_service import SttTtsService
from ...utils.openai_util import OpenAIUtil
from ...utils.rsp_util import ExerciseGameHandler
from typing import Optional


class SttTtsServiceImpl(SttTtsService):
    def __init__(self, settings, logger, mqtt_client):
        self.settings = settings
        self.logger = logger
        self.openai_util = OpenAIUtil(
            api_url=getattr(settings, "gms_api_url", None),
            api_key=getattr(settings, "gms_api_key", None),
        )
        self.mqtt_client = mqtt_client
        self.exercise_handler = ExerciseGameHandler(mqtt_client, logger)

        self.mqtt_client.subscriptions["rsp_res"] = self._handle_rsp_response

    async def _handle_rsp_response(self, topic: str, payload: str):
        self.logger.info(f"Received RSP response on {topic}: {payload}")
        self.handle_worker_response(payload)

    async def speech_to_text(
        self, audio_data: bytes, filename: str = "audio.webm"
    ) -> str:
        self.logger.info("Speech-to-Text requested")
        result = await self.openai_util.stt(audio_data)

        if "체조" in result:
            self.logger.info("Detected command to start exercise")
            await self.exercise_handler.start_excercise_game(self.text_to_speech)

        return result

    async def text_to_speech(self, text: str) -> bytes:
        self.logger.info("Text-to-Speech requested")
        audio_data = self.openai_util.tts(text=text)

        payload = {
            "audio_base64": base64.b64encode(audio_data).decode("utf-8"),
            "mime_type": "audio/mpeg",
        }
        payload = json.dumps(payload)

        await self.mqtt_client.publish(payload=payload, topic="buriburi/robot/all/tts")
        return audio_data

    def handle_worker_response(self, payload):
        self.exercise_handler.handle_worker_response(payload)
