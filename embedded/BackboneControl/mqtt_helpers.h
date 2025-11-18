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

  static bool wifiConnecting = false;
  if (wifiConnecting) {
    return;
  }

  wifiConnecting = true; // 연결 시도 시작 플래그
  WiFi.mode(WIFI_STA);

  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi connecting");
  
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) { // 20초 타임아웃
      Serial.println("\nWiFi connection failed. Retrying...");
      
      wifiConnecting = false; // 플래그를 false로 설정하여 loop()에서 재시도할 수 있도록 함
      return; 
    }
  }
  
  wifiConnecting = false; // 연결 성공
  Serial.println("\nWiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // ===== NTP 시간 동기화 =====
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

  // "set_joint" 명령이 아닐 때만 초기 자세로 이동
  if (strcmp(cmd, "set_joint") != 0) {
    moveInitPose(); // (servo_actions.h 에 있는 함수 호출)
    delay(300); // 90도로 돌아갈 시간을 주기 위한 유일한 delay
  }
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

    if (id == 1)      neckYawServo.write(angle);
    else if (id == 2) neckPitchServo.write(angle);
    else if (id == 3) waistYawServo.write(angle);
  } else {
    // 'set_joint'를 제외한 모든 문자열 기반 명령어를 매핑 테이블로 처리
    executeCommand(cmd);
  }
}


// MQTT 브로커에 연결하고 토픽을 구독하는 함수
void ensureMqttConnected() {
  if (mqttClient.connected()) {
    return;
  }

  // MQTT 연결 시도 전에 WiFi 연결 상태 확인
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected. Skipping MQTT connection attempt.");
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

  // 현재 시간을 Last Will and Testament(LWT) 메시지에 사용 (필요하다면 활성화)
  /*
  char lastWillMessage[64];
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    strftime(lastWillMessage, sizeof(lastWillMessage), "Disconnected at %H:%M:%S", &timeinfo);
  } else {
    strcpy(lastWillMessage, "Disconnected (time sync failed)");
  }
  */

  Serial.printf("\nConnecting to MQTT broker: %s:%d\n", MQTT_HOST, MQTT_PORT);
  if (mqttClient.connect(clientId.c_str(), MQTT_USERNAME, MQTT_PASSWORD /*, LWT_TOPIC, LWT_QOS, LWT_RETAIN, lastWillMessage */ )) {
    Serial.println("connected");
    // 구독할 토픽 설정
    mqttClient.subscribe(SUB_TOPIC); // 공용 토픽
    mqttClient.subscribe(SUB_TOPIC_BACKBONE); // 백본 전용 토픽
    Serial.print("Subscribed to: ");
    Serial.println(SUB_TOPIC);
    Serial.print("Subscribed to: ");
    Serial.println(SUB_TOPIC_BACKBONE);
  } else {
    Serial.print("failed, rc=");
    Serial.print(mqttClient.state());
    if (mqttClient.state() == -2) {
      Serial.println(" (MQTT_CONNECT_FAILED). Please check MQTT broker address, port, and network connectivity.");
    } else {
      Serial.println(" try again in 5 seconds");
    }
    // 5초 후 재시도 (loop()에서 재시도 타이머가 관리함)
  }
}