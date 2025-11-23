#pragma once

void handleCallToriAction() {
  static float startYaw, startPitch, startWaist;

  switch (actionStep) {
    case 0: // 허리 정렬
      moveTo(2, SERVO_WAIST_YAW_INIT, 300);
      actionStep = 1;
      break;
    case 1: // 왼쪽 보기
      if (!isMoving()) {
        Serial.println("[ACTION] Call Tori (Smooth): Step 0");
        startYaw = servoAnims[0].currentAngle;
        startPitch = servoAnims[1].currentAngle;
        startWaist = servoAnims[2].currentAngle;
        moveTo(0, 130, 1000);
        moveTo(2, 110, 1200);
        actionStep = 2;
      }
      break;
    case 2: // 오른쪽 보기
      if (!isMoving()) {
        Serial.println("[ACTION] Call Tori (Smooth): Step 1");
        moveTo(0, 50, 1000);
        moveTo(2, 70, 1200);
        actionStep = 3;
      }
      break;
    case 3: // 원위치 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Call Tori (Smooth): Step 2 (Finish)");
        moveInitPose(); // config.h에 정의된 초기 자세로 돌아감
        actionStep = 4;
      }
      break;
    case 4: // 종료
      if (!isMoving()) {
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}