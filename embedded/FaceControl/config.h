#pragma once

// ===== WiFi =====
#define WIFI_SSID        "iptime Mesh"
#define WIFI_PASS        "0553213247"

// ===== MQTT =====
#define MQTT_HOST        "ios.kr"     // 브로커 호스트명/IP
#define MQTT_PORT        1883          // 일반 TCP MQTT 포트
#define BASE_TOPIC       "buriburi"   // 프론트/로봇과 동일한 base

// 로봇 명령을 그대로 듣고 싶으면 ROBOT_RX 를 사용합니다.
#define SUB_TOPIC_ROBOT  BASE_TOPIC "/robot/rx"
// 얼굴 전용 토픽을 쓰고 싶으면 FACE_RX 를 사용하고, 코드에서 선택하세요.
#define SUB_TOPIC_FACE   BASE_TOPIC "/face/rx"

// ===== LED(MATRIX) =====
#define LED_PIN          5
#define LED_CHIPSET      WS2812B
#define LED_COLOR_ORDER  GRB
#define LED_BRIGHTNESS   10
#define MATRIX_W         16
#define MATRIX_H         16
#define SERPENTINE       1   // 1: 지그재그, 0: 고정 방향
