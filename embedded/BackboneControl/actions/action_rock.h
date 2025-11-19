#pragma once

void handleRockAction() {
  static float startPitch;

  switch (actionStep) {
    case 0: // 반동 준비
      Serial.println("[ACTION] Rock (Smooth): Step 0");
      startPitch = servoAnims[1].currentAngle;
      moveTo(0, SERVO_NECK_YAW_INIT, 300); // 목 회전을 초기 각도로 고정
      moveTo(1, SERVO_NECK_PITCH_INIT, 300); // 목 상하를 초기 각도로 고정
      // moveTo(1, startPitch - 10, 150); // 위로 살짝 - Pitch 고정으로 대체
      actionStep = 1;
      break;
    case 1: // 아래로 쿵 찍기
      if (!isMoving()) {
        Serial.println("[ACTION] Rock (Smooth): Step 1");
        moveTo(1, startPitch + 25, 300); // 아래로 강하게
        actionStep = 2;
      }
      break;
    case 2: // 원위치로 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Rock (Smooth): Step 2 (Finish)");
        moveTo(1, startPitch, 300);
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