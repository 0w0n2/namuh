#pragma once

void handleNodAction() {
  static float startPitch;

  switch (actionStep) {
    case 0: // 첫번째 끄덕임
      Serial.println("[ACTION] Nod (Smooth): Step 0");
      startPitch = servoAnims[1].currentAngle;
      moveTo(1, startPitch - 20, 300);
      actionStep = 1;
      break;
    case 1: // 첫번째 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Nod (Smooth): Step 1");
        moveTo(1, startPitch, 300);
        actionStep = 2;
      }
      break;
    case 2: // 두번째 끄덕임
      if (!isMoving()) {
        Serial.println("[ACTION] Nod (Smooth): Step 2");
        moveTo(1, startPitch - 20, 300);
        actionStep = 3;
      }
      break;
    case 3: // 두번째 복귀
      if (!isMoving()) {
        Serial.println("[ACTION] Nod (Smooth): Step 3 (Finish)");
        moveTo(1, startPitch, 300);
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