from pydantic import BaseModel


class MQTTPublishRequest(BaseModel):
    topic: str
    payload: str

    class Config:
        json_schema_extra = {
            "example": {
                "topic": "buriburi",
                "payload": '{"type": "command","command": "init_pose","robot_id": "all"}',
            }
        }


class MQTTSubscribeRequest(BaseModel):
    topic: str
