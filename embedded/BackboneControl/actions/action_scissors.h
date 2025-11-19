#pragma once

void handleScissorsAction() {
  static float startWaist;

  switch (actionStep) {
    case 0: // 반동 준비
      Serial.println("[ACTION] Scissors (Smooth): Step 0");
      startWaist = servoAnims[2].currentAngle;
      moveTo(0, SERVO_NECK_YAW_INIT, 300); // 목 회전을 초기 각도로 고정
      moveTo(1, SERVO_NECK_PITCH_INIT, 300); // 목 상하를 초기 각도로 고정
      moveTo(2, startWaist + 15, 150); // 오른쪽으로 살짝
      actionStep = 1;
      break;
    case 1: // 왼쪽으로 확 틀기
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 1");
        moveTo(2, startWaist - 30, 300); // 왼쪽 끝으로
        actionStep = 2;
      }
      break;
    case 2: // 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Scissors (Smooth): Step 2 (Finish)");
        moveTo(2, startWaist, 300);
        actionStep = 3;
      }
      break;
    case 3: // 종료
      if (!isMoving()) {
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}