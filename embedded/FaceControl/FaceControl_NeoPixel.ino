#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
// CRGB 타입/버퍼 호환을 위해 FastLED의 자료형만 사용 (하드웨어 제어는 NeoPixel이 담당)
#include <FastLED.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"   // 사용자 설정 (WiFi/MQTT, 토픽 등)
#include "expressions.h" // renderExpression(), clearAll() 등 - CRGB 배열에 그리는 방식 그대로 사용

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
#ifndef LED_BRIGHTNESS
#define LED_BRIGHTNESS 10
#endif
#ifndef LED_COLOR_ORDER
#define LED_COLOR_ORDER GRB
#endif
#ifndef FPS
#define FPS 30  // 안정적 표현을 위해 기본 30fps 권장
#endif

#define NUM_LEDS (MATRIX_W * MATRIX_H)

// FastLED과 expressions가 사용하는 픽셀 버퍼 (표정은 여기에 그려짐)
CRGB leds[NUM_LEDS];
CRGB *getLedsPtr() { return leds; }
CRGB ledsAlias[1]; // dummy to silence -Wweak-vtables on some toolchains
CRGB * __attribute__((weak)) ledsExtern = leds; // expressions.h에서 extern 참조 가정

// LED_COLOR_ORDER -> Adafruit_NeoPixel 순서 매핑
#if LED_COLOR_ORDER == GRB
  #define NEOPIXEL_ORDER NEO_GRB
#elif LED_COLOR_ORDER == RGB
  #define NEOPIXEL_ORDER NEO_RGB
#elif LED_COLOR_ORDER == BRG
  #define NEOPIXEL_ORDER NEO_BRG
#elif LED_COLOR_ORDER == RBG
  #define NEOPIXEL_ORDER NEO_RBG
#elif LED_COLOR_ORDER == GBR
  #define NEOPIXEL_ORDER NEO_GBR
#elif LED_COLOR_ORDER == BGR
  #define NEOPIXEL_ORDER NEO_BGR
#else
  #define NEOPIXEL_ORDER NEO_GRB
#endif

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEOPIXEL_ORDER + NEO_KHZ800);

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

void pushToStrip() {
  // 표현이 그려진 CRGB 버퍼를 NeoPixel 스트립으로 복사
  for (uint16_t i = 0; i < NUM_LEDS; i++) {
    const CRGB &c = leds[i];
    strip.setPixelColor(i, c.r, c.g, c.b);
  }
  strip.show();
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

  // NeoPixel 초기화
  strip.begin();
  strip.setBrightness(LED_BRIGHTNESS); // 0~255
  strip.show(); // 모든 픽셀을 꺼진 상태로 초기화

  clearAll();
  pushToStrip();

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

  // 애니메이션 렌더링 (CRGB 버퍼에 그림)
  renderExpression(gExpr, gFrame++);
  // 버퍼를 NeoPixel 스트립으로 전송
  pushToStrip();

  delay(1000 / FPS);

  // 연결 상태 경고: 오래 끊겨 있으면 에러 표정으로 전환
  static uint32_t lastCheck = 0;
  if (millis() - lastCheck > 2000) {
    lastCheck = millis();
    if (WiFi.status() != WL_CONNECTED || !mqttClient.connected()) {
      setExpression(EXPR_ERROR);
    }
  }
}
