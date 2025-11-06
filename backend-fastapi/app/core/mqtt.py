import asyncio
import logging
import ssl
from typing import Callable, Dict, Optional
from aiomqtt import Client, MqttError
from app.core.load_settings import Settings


class MQTTClient:
    def __init__(self, settings: Settings, logger: logging.Logger):
        self.settings = settings
        self.logger = logger
        self.client: Optional[Client] = None
        self._connected_client: Optional[Client] = None
        self.subscriptions: Dict[str, Callable[[str], None]] = {}
        self._running = False

    async def connect(self):
        try:
            tls_context = ssl.create_default_context()

            self.client = Client(
                hostname=self.settings.mqtt_host,
                port=self.settings.mqtt_port,
                username=self.settings.mqtt_username,
                password=self.settings.mqtt_password,
                keepalive=self.settings.mqtt_keepalive,
                tls_context=tls_context,
            )

            self._connected_client = await self.client.__aenter__()
            self.logger.info("Connected to MQTT broker")
            self._running = True
        except Exception as e:
            self.logger.error(f"Failed to connect to MQTT broker: {e}")
            raise

    async def disconnect(self):
        self._running = False
        if self.client and self._connected_client:
            try:
                await self.client.__aexit__(None, None, None)
                self.logger.info("Disconnected from MQTT broker")
            except Exception as e:
                self.logger.error(f"Error during disconnect: {e}")

        self.client = None
        self._connected_client = None

    async def publish(self, payload: str, topic: str = "buriburi"):
        if not self._connected_client:
            self.logger.error("MQTT 클라이언트가 연결되지 않았습니다.")
            raise MqttError("MQTT client not connected")

        try:
            await self._connected_client.publish(topic, payload=payload)
            self.logger.info(f"메시지 발행: {topic} -> {payload}")
        except MqttError as e:
            self.logger.error(f"메시지 발행 실패: {e}")
            raise

    async def subscribe(self, topic: str, callback: Callable):
        if not self._connected_client:
            self.logger.error("MQTT 클라이언트가 연결되지 않았습니다.")
            raise MqttError("MQTT client not connected")

        try:
            await self._connected_client.subscribe(topic)
            self.subscriptions[topic] = callback
            self.logger.info(f"토픽 구독: {topic}")
        except MqttError as e:
            self.logger.error(f"토픽 구독 실패: {e}")
            raise

    async def unsubscribe(self, topic: str):
        if not self._connected_client:
            self.logger.error("MQTT 클라이언트가 연결되지 않았습니다.")
            return

        try:
            await self._connected_client.unsubscribe(topic)
            self.subscriptions.pop(topic, None)
            self.logger.info(f"토픽 구독 해제: {topic}")
        except MqttError as e:
            self.logger.error(f"토픽 구독 해제 실패: {e}")
            raise

    async def listen(self):
        if not self._connected_client:
            self.logger.error("MQTT 클라이언트가 연결되지 않았습니다.")
            return

        try:
            self.logger.info("MQTT listener started")
            async for message in self._connected_client.messages:
                topic = str(message.topic)
                payload = message.payload.decode()

                self.logger.info(f"메시지 수신: {topic} -> {payload}")

                if topic in self.subscriptions:
                    await self.subscriptions[topic](topic, payload)

        except MqttError as e:
            self.logger.error(f"메시지 수신 오류: {e}")
        except asyncio.CancelledError:
            self.logger.info("MQTT 리스너가 중지되었습니다.")
        finally:
            self.logger.info("MQTT listener stopped")

    def is_connected(self) -> bool:
        return self._running and self._connected_client is not None
