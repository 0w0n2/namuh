#pragma once
#include "../config.h"

void handleScissorsAction() {
  static float startWaist;
  static unsigned long delayStartTime;

  switch (actionStep) {
    case 0:  // 7초 지연 시작
      Serial.println("[ACTION] Scissors (Smooth): 7초 지연 시작.");
      delayStartTime = millis();
      actionStep = 1;
      break;
    case 1:  // 7초 대기 후 반동 준비
      if (millis() - delayStartTime >= ACTION_DELAY) {
        Serial.println("[ACTION] Scissors (Smooth): Step 0");
        startWaist = servoAnims[2].currentAngle;
        moveTo(0, SERVO_NECK_YAW_INIT, 300);    // 목 회전을 초기 각도로 고정
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);  // 목 상하를 초기 각도로 고정
        moveTo(2, startWaist + 15, 150);        // 오른쪽으로 살짝
        actionStep = 2;
      }
      break;
    case 2:  // 왼쪽으로 확 틀기
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 1");
        moveTo(2, startWaist - 30, 300);  // 왼쪽 끝으로
        actionStep = 3;
      }
      break;
    case 3:  // 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 2 (Finish)");
        moveTo(2, startWaist, 300);
        actionStep = 4;
      }
      break;
    case 4:  // 종료
      if (!isMoving()) {
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}