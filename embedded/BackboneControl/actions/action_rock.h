#pragma once
#include "../config.h"

void handleRockAction() {
  static float startPitch;
  static unsigned long delayStartTime;

  switch (actionStep) {
    case 0:  // 7초 지연 시작
      Serial.println("[ACTION] Rock (Smooth): 7초 지연 시작.");
      delayStartTime = millis();
      actionStep = 1;
      break;
    case 1:  // 7초 대기 후 반동 준비
      if (millis() - delayStartTime >= MEDIAPIPE_ACTION_DELAY) {
        Serial.println("[ACTION] Rock (Smooth): Start delay (");
        Serial.print(MEDIAPIPE_ACTION_DELAY / 1000);
        Serial.println(" seconds).");
        
        startPitch = servoAnims[1].currentAngle;
        moveTo(0, SERVO_NECK_YAW_INIT, 300);    // 목 회전을 초기 각도로 고정
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);  // 목 상하를 초기 각도로 고정
        // moveTo(1, startPitch - 10, 150); // 위로 살짝 - Pitch 고정으로 대체
        actionStep = 2;
      }
      break;
    case 2:  // 아래로 쿵 찍기
      if (!isMoving()) {
        Serial.println("[ACTION] Rock (Smooth): Step 1");
        moveTo(1, startPitch + 25, 300);  // 아래로 강하게
        actionStep = 3;
      }
      break;
    case 3:  // 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Rock (Smooth): Step 2");
        moveTo(1, startPitch, 300);
        actionStep = 4;
      }
      break;
    case 4:  // 종료
      if (!isMoving()) {
        Serial.println("[ACTION] Rock (Smooth): Step 3 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}