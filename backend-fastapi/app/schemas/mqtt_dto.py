from pydantic import BaseModel


class MQTTPublishRequest(BaseModel):
    topic: str
    payload: str


class MQTTSubscribeRequest(BaseModel):
    topic: str
