#pragma once

// ===== Private Credentials =====
#include "secrets.h"

// ===== MQTT =====
// #define MQTT_HOST                              // 브로커 호스트명/IP
// #define MQTT_PORT                              // SSL MQTT 포트
#define MQTT_TLS         1                     // 1=TLS 사용, 0=비활성
#define MQTT_TLS_INSECURE 1                    // 1=서버 인증서 검증 생략(개발용)
// #define MQTT_USERNAME    
// #define MQTT_PASSWORD    
#define BASE_TOPIC       "buriburi"             // 기본 토픽(프론트/로봇과 동일한 base)

// 구독할 토픽 (로봇 명령 채널)
#define SUB_TOPIC        BASE_TOPIC "/robot/all/command"
// #define SUB_TOPIC        BASE_TOPIC "/robot/hye"

// ===== Servo Motors =====
// 서보모터를 연결한 ESP32의 GPIO 핀 번호

// --- 목 제어 ---
#define SERVO_PIN_NECK_YAW   4   // 목 좌우 회전 (Pan)
#define SERVO_PIN_NECK_PITCH 17   // 목 상하 끄덕임 (Tilt)

// --- 몸통 제어 ---
#define SERVO_PIN_WAIST_YAW  18   // 허리 좌우 회전 (Pan)
// #define SERVO_PIN_WAIST_PITCH 16  // 허리 상하 끄덕임