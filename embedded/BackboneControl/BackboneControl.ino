/*
  ESP32 Servo Motor Control via MQTT

  이 예제는 ESP32 보드를 사용하여 3개의 서보모터를 제어하고,
  MQTT 프로토콜을 통해 백엔드로부터 명령을 받아 동작합니다.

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
Servo neckYawServo;       // 목 좌우 회전 (Pan)
Servo neckPitchServo;     // 목 상하 끄덕임 (Tilt)
Servo waistYawServo;      // 허리 좌우 회전 (Pan)`

// ===== 상태 관리 (자동(idle)/명령) =====
bool isIdle = true;
unsigned long lastIdleMoveTime = 0;
unsigned long lastCommandTime = 0;
const long idle MoveInterval = 5000; // 5초마다 자동 동작
const long commandTimeoutInterval = 10000; // 10초 명령 대기 타임아웃(마지막 명령 후 10초 지나면 idle로 복귀)

// ===== 서보모터 제어 함수 =====
// 초기 자세로 이동
void moveInitPose() {
  Serial.println("Moving to initial pose... (90 degree)");
  neckYawServo.write(90);
  neckPitchServo.write(90);
  waistYawServo.write(90);
}

// idle 시 움직임 함수
void performIdleMove() {
  long newYaw = random(75, 105);
  long newPitch = random(85, 95);

  Serial.printf("Performing idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);

  neckYawServo.write(newYaw);
  delay(50);
  neckPitchServo.write(newPitch);
  delay(50);
  waistYawServo.write(newYaw);

  lastIdleMoveTime = millis();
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

  // ===== 명령 수신 시 idle 모드 중지 및 초기화 =====
  Serial.println("Received command. Stopping idle mode...");
  isIdle = false;
  lastCommandTime = millis();   // 마지막 명령 시간 갱신

  moveIdle();
  delay(300);
  // =======================================================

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
    moveNod(); // 아침인사로 끄덕이기
  } else if (strcmp(cmd, "good_night") == 0) {
    neckPitchServo.write(120); // 잘자요 인사로 고개 숙이기
  } else if (strcmp(cmd, "hungry") == 0) {
    moveShakeHead(); // 배고플때 도리도리
  }
  
  lastCommandTime = millis();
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

  randomSeed(analogRead(36)); // 랜덤 시드 초기화(아날로그 핀의 노이즈를 시드로 사용(연결 X))

  Serial.println("ESP32 Neck Servo Control via MQTT");

  // 서보모터 초기화
  neckYawServo.attach(SERVO_PIN_NECK_YAW);
  neckPitchServo.attach(SERVO_PIN_NECK_PITCH);
  waistYawServo.attach(SERVO_PIN_WAIST_YAW);
  Serial.printf("Neck Yaw Servo attached to pin %d\n", SERVO_PIN_NECK_YAW);
  Serial.printf("Neck Pitch Servo attached to pin %d\n", SERVO_PIN_NECK_PITCH);
  Serial.printf("Waist Yaw Servo attached to pin %d\n", SERVO_PIN_WAIST_YAW);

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
