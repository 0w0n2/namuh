from pydantic import BaseModel
from app.schemas.mqtt_enum import MQTTCommand


class MQTTPayload(BaseModel):
    type: str = "status"
    command: MQTTCommand
    who: str = "backend"
    robot_id: str = "all"

    class Config:
        json_schema_extra = {
            "example": {
                "type": "command",
                "command": "init_pose",
                "who": "backend",
                "robot_id": "all",
            }
        }


class MQTTPublishRequest(BaseModel):
    topic: str
    payload: MQTTPayload

    class Config:
        json_schema_extra = {
            "example": {
                "topic": "buriburi/robot/all/command",
                "payload": {
                    "type": "command",
                    "command": "init_pose",
                    "who": "backend",
                    "robot_id": "all",
                },
            }
        }


class MQTTSubscribeRequest(BaseModel):
    topic: str


class MQTTPublishTTSRequest(BaseModel):
    topic: str
    payload: str

    class Config:
        json_schema_extra = {
            "example": {
                "topic": "buriburi/robot/all/tts",
                "payload": "<base64 인코딩된 오디오 데이터>",
            }
        }