#pragma once
#include "../config.h"

void handlePaperAction() {
  static float startWaist;
  static unsigned long delayStartTime;

  switch (actionStep) {
    case 0:  // 7초 지연 시작
      Serial.println("[ACTION] Paper (Smooth): Start delay (");
      Serial.print(MEDIAPIPE_ACTION_DELAY / 1000);
      Serial.println(" seconds).");
        
      delayStartTime = millis();
      actionStep = 1;
      break;
    case 1:  // 일단 정면을 바라보며 자세 리셋
      if (millis() - delayStartTime >= MEDIAPIPE_ACTION_DELAY) {
        Serial.println("[ACTION] Paper (Smooth): Step 0");
        startWaist = servoAnims[2].currentAngle;

        // 목을 초기 각도로 고정
        moveTo(0, SERVO_NECK_YAW_INIT, 300);  
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);
        
        // 허리를 왼쪽으로 30도 틀어 반동 준비 (60도 안전 범위 내)
        moveTo(2, startWaist - 30, 200);        // 왼쪽으로 살짝
        actionStep = 2;
      }
      break;
    case 2:  // 왼쪽으로 웅크리기
      if (!isMoving()) {
        Serial.println("[ACTION] Paper (Smooth): Step 1");
        moveTo(0, SERVO_NECK_YAW_INIT - 20, 200);
        moveTo(1, SERVO_NECK_PITCH_INIT + 10, 200);
        moveTo(2, startWaist - 30, 200);
        actionStep = 3;
      }
      break;
    case 3:  // 허리, 목 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Paper (Smooth): Step 2");
        moveTo(2, startWaist + 20, 300);
        moveTo(0, SERVO_NECK_YAW_INIT + 30, 300);
        moveTo(1, SERVO_NECK_PITCH_INIT - 10, 300);
        
        actionStep = 4;
      }
      break;
    case 4:  // [복귀] 원위치
      if (!isMoving()) {
        Serial.println("[ACTION] Paper (Smooth): Step 3");
        
        moveTo(2, startWaist, 300);
        moveTo(0, SERVO_NECK_YAW_INIT, 300);
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);
        
        actionStep = 5;
      }
      break;
    case 5:  // 종료
      if (!isMoving()) {
        Serial.println("[ACTION] Paper (Smooth): Step 4 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}