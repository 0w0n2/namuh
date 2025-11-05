#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
// FastLED가 ESP32에서 기본 RMT 백엔드를 쓰다가 RMT 인터럽트 자원 부족 에러가 날 수 있어
// I2S 백엔드로 강제 전환합니다. (RMT 충돌 회피)
#define FASTLED_ESP32_I2S 1
#define FASTLED_RMT_MAX_CHANNELS 1
#include <FastLED.h>
#include <ArduinoJson.h>

#include "config.h" // 사용자 설정 (config.example.h를 복사해 config.h로 사용)
#include "expressions.h"

// ===== LED setup =====
#ifndef MATRIX_W
#define MATRIX_W 16
#endif
#ifndef MATRIX_H
#define MATRIX_H 16
#endif
#ifndef LED_PIN
#define LED_PIN 5
#endif
#ifndef LED_CHIPSET
#define LED_CHIPSET WS2812B
#endif
#ifndef LED_COLOR_ORDER
#define LED_COLOR_ORDER GRB
#endif
#ifndef LED_BRIGHTNESS
#define LED_BRIGHTNESS 10
#endif

#ifndef FPS
#define FPS 30  // 안정적 표현을 위해 기본 30fps 권장
#endif

#define NUM_LEDS (MATRIX_W * MATRIX_H)
CRGB leds[NUM_LEDS];
CRGB *getLedsPtr() { return leds; }
CRGB ledsAlias[1]; // dummy to silence -Wweak-vtables on some toolchains
CRGB * __attribute__((weak)) ledsExtern = leds; // referenced by expressions.h via extern

// ===== WiFi/MQTT =====
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// 구독 토픽: 기본은 로봇 명령 채널 사용
static const char *kSubTopic = SUB_TOPIC_ROBOT; // 필요 시 SUB_TOPIC_FACE로 교체

// 상태/표정 관리
volatile uint8_t gExpr = EXPR_NEUTRAL;
uint32_t gLastExprAt = 0;
uint32_t gFrame = 0;

// ===== Helpers =====
void setExpression(uint8_t expr) {
  gExpr = expr;
  gLastExprAt = millis();
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi connecting");
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
    if (millis() - start > 15000) break;
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("WiFi OK: "); Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi FAILED");
  }
}

void ensureMqttConnected() {
  if (mqttClient.connected()) return;
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback([](char *topic, byte *payload, unsigned int length){
    // MQTT message handler
    StaticJsonDocument<512> doc;
    DeserializationError err = deserializeJson(doc, payload, length);
    if (err) {
      // ignore non-json
      return;
    }
    const char* type = doc["type"] | "";
    if (strcmp(type, "command") != 0) return;
    const char* cmd = doc["command"] | "";

    if (strcmp(cmd, "start_face_tracking") == 0) {
      setExpression(EXPR_TRACKING);
    } else if (strcmp(cmd, "stop_face_tracking") == 0) {
      setExpression(EXPR_NEUTRAL);
    } else if (strcmp(cmd, "init_pose") == 0) {
      setExpression(EXPR_HAPPY);
    } else if (strcmp(cmd, "make_heart") == 0) {
      setExpression(EXPR_HEART);
    } else if (strcmp(cmd, "make_hug") == 0) {
      setExpression(EXPR_HUG);
    } else if (strcmp(cmd, "set_joint") == 0 || strcmp(cmd, "set_joints") == 0 || strcmp(cmd, "nudge_joint") == 0) {
      setExpression(EXPR_THINKING);
    } else if (strcmp(cmd, "start_follow") == 0) {
      setExpression(EXPR_FOLLOW_ON);
    } else if (strcmp(cmd, "end_follow") == 0) {
      setExpression(EXPR_NEUTRAL);
    }
  });

  Serial.print("MQTT connecting");
  while (!mqttClient.connected()) {
    String cid = String("face-esp32-") + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqttClient.connect(cid.c_str())) {
      mqttClient.subscribe(kSubTopic);
      Serial.print("\nsubscribed: "); Serial.println(kSubTopic);
      break;
    } else {
      Serial.print("."); delay(1000);
      if (WiFi.status() != WL_CONNECTED) break;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  FastLED.addLeds<LED_CHIPSET, LED_PIN, LED_COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(LED_BRIGHTNESS);
  // WS2812B 저밝기에서 보이는 반짝임(시간적 디더링)을 줄이기 위해 디더링 비활성화
  FastLED.setDither(false);
  // 과도한 갱신으로 인한 잔상/깜빡임 방지를 위해 최대 리프레시 제한(Hz)
  FastLED.setMaxRefreshRate(100);
  clearAll(); FastLED.show();

  connectWiFi();
  ensureMqttConnected();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!mqttClient.connected()) {
    ensureMqttConnected();
  }
  mqttClient.loop();

  // 애니메이션 렌더링
  renderExpression(gExpr, gFrame++);
  FastLED.show();
  FastLED.delay(1000 / FPS);

  // 연결 상태 경고: 오래 끊겨 있으면 에러 표정으로 전환
  static uint32_t lastCheck = 0;
  if (millis() - lastCheck > 2000) {
    lastCheck = millis();
    if (WiFi.status() != WL_CONNECTED || !mqttClient.connected()) {
      setExpression(EXPR_ERROR);
    }
  }
}
