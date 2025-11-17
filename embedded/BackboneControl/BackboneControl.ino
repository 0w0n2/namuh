/*
  ESP32 Servo Motor Control via MQTT

  이 예제는 ESP32 보드를 사용하여 2개의 서보모터를 제어하고,
  MQTT 프로토콜을 통해 백엔드로부터 명령을 받아 동작합니다.

  참고 프로젝트:
  - FaceControl: WiFi, MQTT 연결 및 메시지 처리 구조
  - BotControl (MQTT_SPEC.md): MQTT 통신 규격
  - ServoMotor: 서보 제어 기본 로직

  필요한 라이브러리:
  - PubSubClient (by Nick O'Leary)
  - ArduinoJson (by Benoit Blanchon)
  - ESP32Servo (by Kevin Harrington / John K. Bennett)
    - Arduino IDE의 라이브러리 매니저나 PlatformIO에서 설치할 수 있습니다.
*/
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

// MQTT 클라이언트 객체 생성
#if defined(MQTT_TLS) && MQTT_TLS
WiFiClientSecure espClient;
#else
WiFiClient espClient;
#endif
PubSubClient mqttClient(espClient);

// 서보모터 객체 생성 (기능에 맞는 이름 사용)
Servo neckYawServo;   // 목 좌우 회전 (Pan)
Servo neckPitchServo; // 목 상하 끄덕임 (Tilt)

// ===== 서보모터 제어 함수 =====
// 초기 자세로 이동
void moveInitPose() {
  Serial.println("Moving to initial pose...");
  neckYawServo.write(90);
  neckPitchServo.write(90);
}

// 인사 동작
void moveHello() {
  Serial.println("Performing 'hello' motion...");
  // 고개를 살짝 숙였다가 드는 동작
  neckPitchServo.write(110);
  delay(300);
  neckPitchServo.write(90);
  delay(300);
  neckPitchServo.write(110);
  delay(300);
  neckPitchServo.write(90);
}

// 긍정(끄덕임) 동작
void moveNod() {
  Serial.println("Performing 'nod' motion...");
  neckPitchServo.write(100);
  delay(400);
  neckPitchServo.write(80);
  delay(400);
  neckPitchServo.write(100);
  delay(400);
  neckPitchServo.write(90);
}

// 부정(도리도리) 동작
void moveShakeHead() {
  Serial.println("Performing 'shake head' motion...");
  neckYawServo.write(70);
  delay(400);
  neckYawServo.write(110);
  delay(400);
  neckYawServo.write(70);
  delay(400);
  neckYawServo.write(90);
}


// WiFi에 연결하는 함수
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi connecting");
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) { // 20초 타임아웃
      Serial.println("\nWiFi connection failed. Rebooting...");
      ESP.restart();
    }
  }
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

// MQTT 메시지 수신 시 호출될 콜백 함수
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  
  // payload를 문자열로 복사
  char msg[length + 1];
  memcpy(msg, payload, length);
  msg[length] = '\0';
  Serial.println(msg);

  // JSON 파싱
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, msg);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  // MQTT SPEC에 따라 type과 command를 확인
  const char* type = doc["type"] | "";
  if (strcmp(type, "command") != 0) {
    return; // "command" 타입이 아니면 무시
  }
  
  const char* cmd = doc["command"] | "";

  // "set_joint" 명령 처리: id 1=yaw, 2=pitch
  if (strcmp(cmd, "set_joint") == 0) {
    int id = doc["id"];
    int angle = doc["angle"];
    Serial.printf("Received set_joint: id=%d, angle=%d\n", id, angle);

    if (id == 1) {
      neckYawServo.write(angle);
    } else if (id == 2) {
      neckPitchServo.write(angle);
    }
  } 
  // FaceControl과 유사한 명령 처리
  else if (strcmp(cmd, "init_pose") == 0) {
    moveInitPose();
  } else if (strcmp(cmd, "hello") == 0 || strcmp(cmd, "make_hello") == 0) {
    moveHello();
  } else if (strcmp(cmd, "good_morning") == 0) {
    moveNod(); // 예시: 아침인사로 끄덕이기
  } else if (strcmp(cmd, "good_night") == 0) {
    neckPitchServo.write(120); // 예시: 잘자요 인사로 고개 숙이기
  } else if (strcmp(cmd, "hungry") == 0) {
    moveShakeHead(); // 예시: 배고플때 도리도리
  }
  // 여기에 다른 필요한 명령들을 추가할 수 있습니다.
  // 예: else if (strcmp(cmd, "make_heart") == 0) { ... }
}

// MQTT 브로커에 연결하고 토픽을 구독하는 함수
void ensureMqttConnected() {
  if (mqttClient.connected()) {
    return;
  }
  Serial.print("Attempting MQTT connection...");

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);

  // TLS 설정
  #if defined(MQTT_TLS) && MQTT_TLS && defined(MQTT_TLS_INSECURE) && MQTT_TLS_INSECURE
    espClient.setInsecure(); // 개발용: 서버 인증서 검증 안함
  #endif

  // 클라이언트 ID를 ESP32의 MAC 주소 기반으로 생성
  String clientId = "servo-esp32-";
  clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqttClient.connect(clientId.c_str(), MQTT_USERNAME, MQTT_PASSWORD)) {
    Serial.println("connected");
    // 구독할 토픽 설정
    mqttClient.subscribe(SUB_TOPIC);
    Serial.print("Subscribed to: ");
    Serial.println(SUB_TOPIC);
  } else {
    Serial.print("failed, rc=");
    Serial.print(mqttClient.state());
    Serial.println(" try again in 5 seconds");
    // 5초 후 재시도
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("ESP32 Neck Servo Control via MQTT");

  // 서보모터 초기화
  neckYawServo.attach(SERVO_PIN_NECK_YAW);
  neckPitchServo.attach(SERVO_PIN_NECK_PITCH);
  Serial.printf("Neck Yaw Servo attached to pin %d\n", SERVO_PIN_NECK_YAW);
  Serial.printf("Neck Pitch Servo attached to pin %d\n", SERVO_PIN_NECK_PITCH);

  // 초기 각도 설정 (90도)
  moveInitPose();

  // WiFi 및 MQTT 연결
  connectWiFi();
}

void loop() {
  // WiFi 및 MQTT 연결 유지
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!mqttClient.connected()) {
    // 5초마다 재연결 시도
    static unsigned long lastReconnectAttempt = 0;
    if (millis() - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = millis();
      ensureMqttConnected();
    }
  } else {
    // 연결된 경우 메시지 루프 처리
    mqttClient.loop();
  }
}
