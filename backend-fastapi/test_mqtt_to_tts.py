"""
MQTT command -> TTS text 테스트 스크립트

이 스크립트는 MQTT 메시지 페이로드(명령어)를 시뮬레이션하여
`TTSInputServiceImpl`을 사용해 텍스트 input을 생성하고, 결과를 JSON으로 저장합니다.

사용법 (프로젝트 루트에서):
    python test_mqtt_to_tts.py

출력:
 - mqtt_tts_results.json (프로젝트 루트)

"""
import json
import os
from datetime import datetime
from typing import List, Dict

from app.services.implementation.tts_input_service_impl import TTSInputServiceImpl


SAMPLE_MQTT_PAYLOADS: List[Dict] = [
    {
        "topic": "buriburi/robot/all/command",
        "payload": {
            "type": "command",
            "command": "init_pose",
            "who": "backend",
            "robot_id": "all",
        },
    },
    {
        "topic": "buriburi/robot/all/command",
        "payload": {
            "type": "command",
            "command": "make_heart",
            "who": "backend",
            "robot_id": "all",
        },
    },
    {
        "topic": "buriburi/robot/all/command",
        "payload": {
            "type": "command",
            "command": "scissors",
            "who": "backend",
            "robot_id": "all",
        },
    },
    {
        "topic": "buriburi/robot/all/command",
        "payload": {
            "type": "command",
            "command": "invalid_command",
            "who": "backend",
            "robot_id": "all",
        },
    },
]


def run_test(payloads: List[Dict]) -> Dict:
    service = TTSInputServiceImpl()
    results = []

    for item in payloads:
        topic = item.get("topic")
        payload = item.get("payload", {})
        command = payload.get("command")

        text = service.get_tts_input(command)

        # 표준화: init_pose인 경우 text는 None (TTS X)
        # 매핑이 없으면 빈 문자열("")이 반환될 수 있음(현재 구현)
        results.append({
            "topic": topic,
            "command": command,
            "text": text,
            "tts_required": True if text else False,
        })

    summary = {
        "timestamp": datetime.now().isoformat(),
        "count": len(results),
        "results": results,
    }
    return summary


def save_results(summary: Dict, path: str) -> None:
    with open(path, "w", encoding="utf-8") as f:
        json.dump(summary, f, ensure_ascii=False, indent=2)


if __name__ == "__main__":
    out = run_test(SAMPLE_MQTT_PAYLOADS)
    out_file = os.path.join(os.getcwd(), "mqtt_tts_results.json")
    save_results(out, out_file)
    print("Saved results to:", out_file)
    print(json.dumps(out, ensure_ascii=False, indent=2))
