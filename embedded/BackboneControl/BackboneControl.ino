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

// 상태 발행을 위한 전역 변수
unsigned long lastStatusPublishTime = 0; // 1. 타이머 변수
const long statusPublishInterval = 250; // 2. 간격 변수 (이름이 잘못되었었음)

// 서보모터 객체
Servo neckYawServo;     // 목 좌우 회전 (Pan)
Servo neckPitchServo;   // 목 상하 끄덕임 (Tilt)
Servo waistYawServo;    // 허리 좌우 회전 (Pan)`

// ===== 상태 관리 (자동(idle)/명령) =====
bool isIdle = true;
unsigned long lastIdleMoveTime = 0;
unsigned long lastCommandTime = 0;

unsigned long nextIdleMoveInterval = 5000;  // 랜덤 타이밍 값. 초기값=5초
// 최소/최대 idle 간격
const long idleMinInterval = 3000; // 최소 3초
const long idleMaxInterval = 8000; // 최대 8초

const long commandTimeoutInterval = 10000; // 10초 명령 대기 타임아웃

// 비동기 액션 동작 관리를 위한 변수
enum ActionType {
  ACTION_NONE,
  ACTION_HELLO,
  ACTION_NOD,
  ACTION_SHAKE
};
ActionType currentAction = ACTION_NONE; // 현재 수행 중인 액션 동작
int actionStep = 0;  // 액션 단계
unsigned long actionLastStepTime = 0; // 마지막 액션 *단계* 시간 (StepTime)

// ===== 서보모터 제어 함수 =====
// 초기 자세로 이동
void moveInitPose() {
  Serial.println("Moving to initial pose... (90 degree)");
  neckYawServo.write(90);
  neckPitchServo.write(90);
  waistYawServo.write(90);
}

// idle 시 움직임 함수 (내부 delay(50)은 매우 짧으므로 유지)
void performIdleMove() {
  long newYaw = random(75, 105);
  long newPitch = random(85, 95);

  Serial.printf("Performing idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);

  neckYawServo.write(newYaw);
  delay(50);
  neckPitchServo.write(newPitch);
  delay(50);

  // 50% 확률로 허리도 살짝 움직임
  if (random(10) < 5) {
    long newWaistYaw = random(80, 100);
    Serial.printf("Performing idle waist move: Waist Yaw=%ld\n", newWaistYaw);
    waistYawServo.write(newWaistYaw);
  }

  lastIdleMoveTime = millis();
  nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
  Serial.printf("Next idle move in %ldms\n", nextIdleMoveInterval);
}

// ===== 비동기(Non-blocking) 액션 함수들 =====
void handleHelloAction() {
  unsigned long now = millis();
  const long stepInterval = 300; // 0.3초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (고개 숙이기 1)
      Serial.println("Non-blocking 'hello' - Step 1/4");
      neckPitchServo.write(110);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.3초 대기 후 고개 들기
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 2/4");
        neckPitchServo.write(90);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.3초 대기 후 고개 숙이기 2
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 3/4");
        neckPitchServo.write(110);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.3초 대기 후 고개 들기 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 4/4 (Finish)");
        neckPitchServo.write(90);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}

void handleNodAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (숙이기 1)
      Serial.println("Non-blocking 'nod' - Step 1/4");
      neckPitchServo.write(100);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (숙이기 2)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 2/4");
        neckPitchServo.write(80);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (숙이기 1)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 3/4");
        neckPitchServo.write(100);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 4/4 (Finish)");
        neckPitchServo.write(90);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}

void handleShakeHeadAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (좌)
      Serial.println("Non-blocking 'shake' - Step 1/4");
      neckYawServo.write(70);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (우)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 2/4");
        neckYawServo.write(110);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (좌)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 3/4");
        neckYawServo.write(70);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 4/4 (Finish)");
        neckYawServo.write(90);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}

void handleCommand() {
  // (타임아웃 갱신: 액션이 진행중이면 타임아웃 시간을 계속 갱신)
  lastCommandTime = millis(); 

  switch (currentAction) {
    case ACTION_HELLO:
      handleHelloAction();
      break;
    case ACTION_NOD:
      handleNodAction();
      break;
    case ACTION_SHAKE:
      handleShakeHeadAction();
      break;
    case ACTION_NONE:
    default:
      // 할 일 없음
      break;
  }
}

// ===== WiFi 및 MQTT 함수 =====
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

  moveInitPose();
  delay(300); // 90도로 돌아갈 시간을 주기 위한 유일한 delay
  // =======================================================

  // 액션 초기화
  currentAction = ACTION_NONE;
  actionStep = 0;
  actionLastStepTime = millis(); 

  // ===== 명령 처리 =====
  if (strcmp(cmd, "set_joint") == 0) {
    int id = doc["id"];
    int angle = doc["angle"];
    Serial.printf("Received set_joint: id=%d, angle=%d\n", id, angle);

    if (id == 1) {
      neckYawServo.write(angle);
    } else if (id == 2) {
      neckPitchServo.write(angle);
    } else if (id == 3) {
      waistYawServo.write(angle);
    }
  }
  else if (strcmp(cmd, "init_pose") == 0) {
    // moveInitPose(); // 위에서 이미 호출됨
  } 
  else if (strcmp(cmd, "hello") == 0 || strcmp(cmd, "make_hello") == 0) {
    currentAction = ACTION_HELLO;
  } else if (strcmp(cmd, "good_morning") == 0) {
    currentAction = ACTION_NOD;
  } else if (strcmp(cmd, "good_night") == 0) {
    neckPitchServo.write(120); // (단순 동작은 즉시 실행)
  } else if (strcmp(cmd, "hungry") == 0) {
    currentAction = ACTION_SHAKE;
  }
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

// ===== setup() 및 loop() =====

void setup() {
  Serial.begin(115200);
  delay(100);

  randomSeed(analogRead(36)); // 랜덤 시드 초기화

  Serial.println("ESP32 Neck Servo Control via MQTT (Non-Blocking)");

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

  // 첫 IDLE 타이머 시작
  lastIdleMoveTime = millis();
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

    // 주기적 상태 발행(수동 조작 위해)
    unsigned long now = millis();
    if (now - lastStatusPublishTime > statusPublishInterval) { 
      lastStatusPublishTime = now;

      StaticJsonDocument<200> doc;
      doc["robot_id"] = "robot_backbone"; // HTML에서 사용할 ID
      JsonArray angles = doc.createNestedArray("angles");
      angles.add(neckYawServo.read());
      angles.add(neckPitchServo.read());
      angles.add(waistYawServo.read());

      char buffer[128];
      serializeJson(doc, buffer);

      // 'buriburi/robot/joint' 토픽으로 상태 발행
      mqttClient.publish(PUB_TOPIC_JOINT, buffer);
    }
  } 

  // ===== 상태 머신 로직 =====
  if (isIdle) { // IDLE 모드
    if (millis() - lastIdleMoveTime > nextIdleMoveInterval) {
      performIdleMove();
    }
  } else { // COMMAND 모드
    
    // 현재 진행 중인 액션(동작)이 있는지 확인
    if (currentAction != ACTION_NONE) {
      handleCommand();
    }
    
    // 타임아웃 체크 (액션이 없을 때만 체크하도록)
    if (millis() - lastCommandTime > commandTimeoutInterval) {
      Serial.println("Command timeout. Returning to idle mode...");
      moveInitPose();
      isIdle = true;
      currentAction = ACTION_NONE; // 타임아웃 시 액션 강제 중지
      actionStep = 0;
      lastIdleMoveTime = millis();
      nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
    }
  }
}