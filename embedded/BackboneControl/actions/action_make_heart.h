#pragma once

void handleMakeHeartAction() {
  static float startYaw, startPitch, startWaist;

  switch (actionStep) {
    case 0: // 갸웃
      Serial.println("[ACTION] Make Heart (Smooth): Step 0");
      startYaw = servoAnims[0].currentAngle;
      startPitch = servoAnims[1].currentAngle;
      startWaist = servoAnims[2].currentAngle;
      moveTo(0, startYaw - 15, 250);
      moveTo(1, startPitch + 15, 250);
      actionStep = 1;
      break;
    case 1: // 허리 둠칫 1
      if (!isMoving()) {
        Serial.println("[ACTION] Make Heart (Smooth): Step 1");
        moveTo(2, startWaist - 15, 350);
        actionStep = 2;
      }
      break;
    case 2: // 허리 둠칫 2
      if (!isMoving()) {
        Serial.println("[ACTION] Make Heart (Smooth): Step 2");
        moveTo(2, startWaist + 15, 350);
        actionStep = 3;
      }
      break;
    case 3: // 원위치 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Make Heart (Smooth): Step 3 (Finish)");
        moveTo(0, startYaw, 250);
        moveTo(1, startPitch, 250);
        moveTo(2, startWaist, 350);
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