#pragma once 

// NTP 시간 동기화를 위한 설정
const long gmtOffset_sec = 9 * 3600;
const int daylightOffset_sec = 0;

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

  // ===== [필수 추가] NTP 시간 동기화 =====
  Serial.print("Setting up time using NTP...");
  configTime(gmtOffset_sec, daylightOffset_sec, "pool.ntp.org");
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    // (시간 동기화 실패 시에도 일단 계속 진행)
  } else {
    Serial.println("Time synchronized");
    Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
  }
  // ======================================
}

// 주기적 상태 발행 함수 (loop에서 호출됨)
void publishStatus() {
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

  moveInitPose(); // (servo_actions.h 에 있는 함수 호출)
  delay(300); // 90도로 돌아갈 시간을 주기 위한 유일한 delay
  // =======================================================

  // 액션 초기화
  currentAction = ACTION_NONE;
  actionStep = 0;
  actionLastStepTime = millis(); 

  // ===== 명령 처리 및 매핑 =====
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
  
  // --- 기존 명령어 매핑 ---
  else if (strcmp(cmd, "hello") == 0 || strcmp(cmd, "make_hello") == 0) {
    currentAction = ACTION_HELLO;
  } else if (strcmp(cmd, "good_morning") == 0) {
    currentAction = ACTION_NOD; // 기존 '끄덕임' 동작 재사용
  } else if (strcmp(cmd, "good_night") == 0) {
    neckPitchServo.write(120); // (단순 동작은 즉시 실행)
  } else if (strcmp(cmd, "hungry") == 0) {
    currentAction = ACTION_SHAKE; // 기존 '도리도리' 동작 재사용
  }

  // --- 신규 명령어 매핑 ---
  else if (strcmp(cmd, "make_heart") == 0) {
    currentAction = ACTION_MAKE_HEART;
  }
  else if (strcmp(cmd, "make_hug") == 0) {
    currentAction = ACTION_MAKE_HUG;
  }
  else if (strcmp(cmd, "scissors") == 0) {
    currentAction = ACTION_SCISSORS;
  }
  else if (strcmp(cmd, "rock") == 0) {
    currentAction = ACTION_ROCK;
  }
  else if (strcmp(cmd, "paper") == 0) {
    currentAction = ACTION_PAPER;
  }
  else if (strcmp(cmd, "ate_all") == 0) {
    currentAction = ACTION_ATE_ALL;
  }
}

// MQTT 브로커에 연결하고 토픽을 구독하는 함수
void ensureMqttConnected() {
  if (mqttClient.connected()) {
    return;
  }
  Serial.print("Attempting MQTT connection...");

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback); // 이 파일 안에 있는 mqttCallback 지정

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