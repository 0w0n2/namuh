#include <Arduino.h>
#include "config.h" // WiFi, MQTT, 핀 설정

#include <WiFi.h>
#if defined(MQTT_TLS) && MQTT_TLS
#include <WiFiClientSecure.h>
#else
#include <WiFiClient.h>
#endif
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>

// ===== 모든 전역 변수들 =====

// MQTT 클라이언트 객체
#if defined(MQTT_TLS) && MQTT_TLS
WiFiClientSecure espClient;
#else
WiFiClient espClient;
#endif
PubSubClient mqttClient(espClient);

// 상태 발행 타이머
unsigned long lastStatusPublishTime = 0;
const long statusPublishInterval = 250; // 0.25초

// 서보모터 객체
Servo neckYawServo;     // 목 좌우 회전 (Pan)
Servo neckPitchServo;   // 목 상하 끄덕임 (Tilt)
Servo waistYawServo;    // 허리 좌우 회전 (Pan)`

// IDLE/COMMAND 상태 관리
bool isIdle = true;
unsigned long lastIdleMoveTime = 0;
unsigned long lastCommandTime = 0;
unsigned long nextIdleMoveInterval = 5000;
const long idleMinInterval = 3000;
const long idleMaxInterval = 8000;
const long commandTimeoutInterval = 10000;

// 비동기 액션(동작) 관리
enum ActionType {
  ACTION_NONE,
  ACTION_HELLO,
  ACTION_NOD,
  ACTION_SHAKE,
  ACTION_MAKE_HEART,
  ACTION_MAKE_HUG,
  ACTION_SCISSORS,
  ACTION_ROCK,
  ACTION_PAPER,
  ACTION_ATE_ALL
};
ActionType currentAction = ACTION_NONE;
int actionStep = 0;
unsigned long actionLastStepTime = 0;

// ===== 로직 파일 =====
#include "servo_actions.h"
#include "mqtt_helpers.h"

// ===== setup() 및 loop() =====

void setup() {
  Serial.begin(115200);
  delay(100);

  randomSeed(analogRead(36)); // 랜덤 시드 초기화

  Serial.println("ESP32 Neck Servo Control via MQTT (Multi-File)");

  // 서보모터 초기화 (servo_actions.h)
  initServos();

  // WiFi 및 MQTT 연결 (mqtt_helpers.h)
  connectWiFi();

  // 첫 IDLE 타이머 시작
  lastIdleMoveTime = millis();
}

void loop() {
  // WiFi 연결 유지 (mqtt_helpers.h)
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // MQTT 연결 유지 및 상태 발행 (mqtt_helpers.h)
  if (!mqttClient.connected()) {
    // 5초마다 재연결 시도
    static unsigned long lastReconnectAttempt = 0;
    if (millis() - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = millis();
      ensureMqttConnected();
    }
  } else {
    // 연결된 경우 메시지 루프 처리 및 상태 발행
    mqttClient.loop();
    publishStatus(); // 250ms마다 상태 발행
  }

  // ===== 메인 상태 머신 로직 =====
  // (로직은 servo_actions.h의 함수들을 호출)
  if (isIdle) { // IDLE 모드
    if (millis() - lastIdleMoveTime > nextIdleMoveInterval) {
      performIdleMove();
    }
  } else { // COMMAND 모드
    
    // 현재 진행 중인 액션(동작)이 있는지 확인
    if (currentAction != ACTION_NONE) {
      handleCommand();
    }
    
    // 타임아웃 체크
    if (millis() - lastCommandTime > commandTimeoutInterval) {
      Serial.println("Command timeout. Returning to idle mode...");
      moveInitPose(); // 원위치
      isIdle = true;
      currentAction = ACTION_NONE; // 액션 강제 중지
      actionStep = 0;
      lastIdleMoveTime = millis();
      nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
    }
  }
}