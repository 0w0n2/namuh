#pragma once
#include "../config.h"

void handleScissorsAction() {
  static float startWaist;
  static unsigned long delayStartTime;

  switch (actionStep) {
    case 0:  // 7초 지연 시작
      Serial.println("[ACTION] Scissors (Smooth): Start delay (");
      Serial.print(MEDIAPIPE_ACTION_DELAY / 1000);
      Serial.println(" seconds).");
      
      delayStartTime = millis();
      actionStep = 1;
      break;
    case 1:  // 7초 대기 후 반동 준비
      if (millis() - delayStartTime >= MEDIAPIPE_ACTION_DELAY) {
        Serial.println("[ACTION] Scissors (Smooth): Step 0 (Align Center)");

        // 현재 허리 각도 저장 (기준점)
        startWaist = servoAnims[2].currentAngle;
        
        // 목과 허리를 정면으로 고정
        moveTo(0, SERVO_NECK_YAW_INIT, 300);    // 목 회전을 초기 각도로 고정
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);  // 목 상하를 초기 각도로 고정

        moveTo(2, startWaist + 15, 150);        // 오른쪽으로 살짝
        actionStep = 2;
      }
      break;
    case 2:  // 왼쪽으로 확 틀기
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 1 (Wind up)");
        moveTo(0, SERVO_NECK_YAW_INIT + 20, 200);
        moveTo(2, startWaist + 15, 200);
        actionStep = 3;
      }
      break;
    case 3:  // 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 2");
        moveTo(0, SERVO_NECK_YAW_INIT - 30, 300);
        moveTo(1, SERVO_NECK_PITCH_INIT + 15, 300);
        moveTo(2, startWaist - 30, 300);
        actionStep = 4;
      }
      break;
    case 4:  // 원위치 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 3");
        
        // 허리 복귀
        moveTo(2, startWaist, 300);
        
        // 목도 정면 복귀
        moveTo(0, SERVO_NECK_YAW_INIT, 300);
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);
        
        actionStep = 5;
      }
      break;
    case 5:  // 종료
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 4 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}