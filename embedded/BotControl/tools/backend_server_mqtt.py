import json
import os
import sys
import time
from typing import Any, Optional

try:
    import paho.mqtt.client as mqtt  # type: ignore
except Exception as e:
    print("paho-mqtt is required. pip install paho-mqtt", file=sys.stderr)
    raise


# WebSocket 백엔드의 라우팅 동작을 그대로 반영한 MQTT 기반 허브입니다.
#
# 토픽 (base = robot_MQTT_BASE, 기본값 'robot'):
#   - 프런트엔드 -> 백엔드:   {base}/frontend/tx
#   - 백엔드 -> 프런트엔드:   {base}/frontend/rx
#   - 케어봇   -> 백엔드:     {base}/robot/tx
#   - 백엔드 -> 케어봇:       {base}/robot/rx
#
# 라우팅 규칙:
#   - 프런트엔드에서 온 메시지 중 '명령(command)'만 케어봇으로 전달합니다.
#   - 케어봇에서 온 모든 메시지/이벤트는 프런트엔드로 전달합니다.
#   - 'hello' 메시지를 받으면 반대편으로 'hello_ack'을 돌려줍니다.
class MQTTHub:

    def __init__(self) -> None:
        # Load config from BotControl/config.json (no getenv)
        base_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        cfg_path = os.path.join(base_dir, "config.json")
        try:
            with open(cfg_path, "r", encoding="utf-8") as f:
                cfg = json.load(f)
        except Exception:
            cfg = {}

        self.host = str(cfg.get("mqtt_host", "ios.kr"))
        self.port = int(cfg.get("mqtt_port", 1883))
        self.base = str(cfg.get("mqtt_base", "buriburi"))
        self.qos = int(cfg.get("mqtt_qos", 0))

        self.topic_frontend_tx = f"{self.base}/frontend/tx"
        self.topic_frontend_rx = f"{self.base}/frontend/rx"
        self.topic_robot_tx = f"{self.base}/robot/tx"
        self.topic_robot_rx = f"{self.base}/robot/rx"

        # paho-mqtt 2.0 이상에서는 Callback API v2를 권장함
        try:
            self.client = mqtt.Client(
                client_id=str(
                    cfg.get("mqtt_server_id", f"robot-backend-{os.getpid()}")
                ),
                clean_session=True,
                protocol=getattr(mqtt, "MQTTv311", 4),
                transport="tcp",
                callback_api_version=getattr(getattr(mqtt, "CallbackAPIVersion", None), "VERSION2", None),  # type: ignore[arg-type]
            )
        except TypeError:
            # 구버전 호환
            self.client = mqtt.Client(
                client_id=str(
                    cfg.get("mqtt_server_id", f"robot-backend-{os.getpid()}")
                ),
                clean_session=True,
            )
        self.client.on_connect = self._on_connect
        self.client.on_message = self._on_message
        self.client.on_disconnect = self._on_disconnect
        # Follow mode state: right arm (leader) -> left arm (follower)
        # Assumption: user moves robot_right; robot_left mirrors angles.
        self.follow_active = False
        self.follow_leader = str(cfg.get("follow_leader", "robot_right"))
        self.follow_follower = str(cfg.get("follow_follower", "robot_left"))
        # default time_ms applied when mirroring
        self.follow_time_ms = int(cfg.get("follow_time_ms", 160))

    def start(self) -> None:
        print(
            f"[mqtt-backend] connecting to mqtt://{self.host}:{self.port} base={self.base}"
        )
        # 초기 연결 실패 시 재시도 (브로커가 아직 안 떠 있을 때 대비)
        while True:
            try:
                self.client.connect(self.host, self.port, keepalive=30)
                break
            except Exception as e:
                print(f"[mqtt-backend] connect failed: {e} | retry in 2s")
                time.sleep(2.0)
        self.client.loop_forever()

    # ---------------- MQTT 콜백 ----------------
    def _on_connect(
        self,
        client: mqtt.Client,
        userdata: Any,
        flags: dict,
        rc: int,
        properties: Optional[Any] = None,
    ):
        print(f"[mqtt-backend] connected rc={rc}")
        # 수신 스트림 구독
        client.subscribe(self.topic_frontend_tx, qos=self.qos)
        client.subscribe(self.topic_robot_tx, qos=self.qos)
        print(
            f"[mqtt-backend] subscribed to: {self.topic_frontend_tx}, {self.topic_robot_tx}"
        )

    def _on_disconnect(
        self,
        client: mqtt.Client,
        userdata: Any,
        rc: int,
        properties: Optional[Any] = None,
    ):
        print(f"[mqtt-backend] disconnected rc={rc}")

    def _safe_pub(self, topic: str, payload: dict, retain: bool = False):
        try:
            data = json.dumps(payload)
            self.client.publish(topic, data, qos=self.qos, retain=retain)
        except Exception as e:
            print(f"[mqtt-backend] publish error to {topic}: {e}")

    def _parse(self, raw: bytes) -> Optional[dict]:
        try:
            return json.loads(raw.decode("utf-8"))
        except Exception:
            return None

    def _on_message(self, client: mqtt.Client, userdata: Any, msg: mqtt.MQTTMessage):
        src = msg.topic
        try:
            payload = self._parse(msg.payload)
        except Exception:
            payload = None
        print(f"[recv] topic={src} payload={msg.payload!r}")

        if payload is None:
            err = {"type": "error", "error": "invalid_json"}
            # 가능한 한 발신 측으로 오류를 반사해서 알림
            if src == self.topic_frontend_tx:
                self._safe_pub(self.topic_frontend_rx, err)
            elif src == self.topic_robot_tx:
                self._safe_pub(self.topic_robot_rx, err)
            return

        # Hello 핸드셰이크
        if payload.get("type") == "hello":
            if src == self.topic_frontend_tx:
                self._safe_pub(
                    self.topic_frontend_rx,
                    {
                        "type": "hello_ack",
                        "role": "frontend",
                        "who_hop": "backend->client",
                    },
                )
            elif src == self.topic_robot_tx:
                self._safe_pub(
                    self.topic_robot_rx,
                    {
                        "type": "hello_ack",
                        "role": "robot",
                        "who_hop": "backend->client",
                    },
                )
            return

        # 프런트엔드에서 온 메시지: 명령만 케어봇으로 전달
        if src == self.topic_frontend_tx:
            is_command = (payload.get("type") == "command") or (
                payload.get("type") in (None, "") and "command" in payload
            )
            if is_command:
                cmd = str(payload.get("command") or "").strip()
                if not cmd:
                    self._safe_pub(
                        self.topic_frontend_rx,
                        {"type": "error", "error": "missing_command"},
                    )
                    return
                # Handle backend-only commands: start_follow / end_follow
                if cmd in ("start_follow", "end_follow"):
                    if cmd == "start_follow":
                        self.follow_active = True
                        # Optional overrides from payload
                        leader = str(payload.get("leader") or self.follow_leader)
                        follower = str(payload.get("follower") or self.follow_follower)
                        tms = int(payload.get("time_ms") or self.follow_time_ms)
                        self.follow_leader = leader
                        self.follow_follower = follower
                        self.follow_time_ms = max(0, tms)
                        self._safe_pub(
                            self.topic_frontend_rx,
                            {
                                "type": "follow_mode",
                                "status": "started",
                                "leader": self.follow_leader,
                                "follower": self.follow_follower,
                                "time_ms": self.follow_time_ms,
                                "who_hop": "backend",
                            },
                        )
                    else:
                        self.follow_active = False
                        self._safe_pub(
                            self.topic_frontend_rx,
                            {
                                "type": "follow_mode",
                                "status": "stopped",
                                "who_hop": "backend",
                            },
                        )
                    return

                # Normal command passthrough to robots
                out = dict(payload)
                out.setdefault("type", "command")
                out["command"] = cmd
                if "who" not in out:
                    out["who"] = "frontend"
                if "who_hop" not in out:
                    out["who_hop"] = "backend->robots"
                self._safe_pub(self.topic_robot_rx, out)
                # 프런트엔드로 server_dispatch 통지
                self._safe_pub(
                    self.topic_frontend_rx,
                    {
                        "type": "server_dispatch",
                        "command": cmd,
                        "status": "sent_to_robots",
                        "who_hop": "backend->frontend",
                    },
                )
            # 명령이 아닌 프런트엔드 메시지는 무시
            return

        # 케어봇에서 온 메시지: 모두 프런트엔드로 전달
        if src == self.topic_robot_tx:
            out = dict(payload)
            if "who_hop" not in out:
                out["who_hop"] = "backend->frontends"
            retain = bool(out.get("type") == "joint_state")
            self._safe_pub(self.topic_frontend_rx, out, retain=retain)

            # Follow mode: mirror leader's joint_state to follower via set_joints
            try:
                if (
                    self.follow_active
                    and out.get("type") == "joint_state"
                    and out.get("robot_id") == self.follow_leader
                    and isinstance(out.get("angles"), list)
                    and len(out.get("angles")) == 6
                ):
                    cmd = {
                        "type": "command",
                        "command": "set_joints",
                        "robot_id": self.follow_follower,
                        "angles": out.get("angles"),
                        "time_ms": self.follow_time_ms,
                        "who": "backend-follow",
                        "who_hop": "backend->robots",
                    }
                    self._safe_pub(self.topic_robot_rx, cmd)
            except Exception as e:
                print(f"[mqtt-backend] follow_mode error: {e}")
            return


def main():
    hub = MQTTHub()
    try:
        hub.start()
    except KeyboardInterrupt:
        print("[mqtt-backend] stopped")


if __name__ == "__main__":
    main()
