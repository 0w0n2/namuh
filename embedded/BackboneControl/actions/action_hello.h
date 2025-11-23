#pragma once

void handleHelloAction() {
  static float startPitch, startWaist;

  switch (actionStep) {
    case 0: // 허리 정렬
      moveTo(2, SERVO_WAIST_YAW_INIT, 300);
      actionStep = 1;
      break;
    
    case 1: // 시작, 각도 저장, 첫번째 끄덕임
      if (!isMoving()) {
        Serial.println("[ACTION] Hello (Smooth): Step 0");
        startPitch = servoAnims[1].currentAngle;
        startWaist = servoAnims[2].currentAngle;
        moveTo(1, startPitch - 20, 300); // 목 숙이기 (방향 수정)
        moveTo(2, startWaist - 15, 400); // 허리 돌리기
        actionStep = 2;
      }
      break;

    case 2: // 첫번째 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Hello (Smooth): Step 1");
        moveTo(1, startPitch, 300);
        actionStep = 3;
      }
      break;

    case 3: // 두번째 끄덕임
      if (!isMoving()) {
        Serial.println("[ACTION] Hello (Smooth): Step 2");
        moveTo(1, startPitch - 20, 300); // 목 숙이기 (방향 수정)
        actionStep = 4;
      }
      break;

    case 4: // 두번째 복귀 & 허리 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Hello (Smooth): Step 3 (Finish)");
        moveTo(1, startPitch, 300);
        moveTo(2, startWaist, 400);
        actionStep = 5;
      }
      break;
    
    case 5: // 모든 움직임이 끝나면 동작 종료
        if (!isMoving()) {
            currentAction = ACTION_NONE;
            detachWaistServo();
        }
        break;
  }
}