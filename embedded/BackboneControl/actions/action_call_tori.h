#pragma once

// "call_tori" 명령을 처리하는 비동기 함수 (상대 위치 기반)
void handleCallToriAction() {
  unsigned long now = millis();
  const long stepInterval = 1000;

  switch (actionStep) {
    case 0:
      Serial.println("[ACTION] Call Tori: Step 0 - Look left");
      safeWriteNeckYaw(130);
      safeWriteWaistYaw(110);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Call Tori: Step 1 - Look right");
        safeWriteNeckYaw(50);
        safeWriteWaistYaw(70);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      if (now - actionLastStepTime > (stepInterval)) {
        Serial.println("[ACTION] Call Tori: Step 2 - Look center");
        moveInitPose();
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3:
      if (now - actionLastStepTime > 500) {
        Serial.println("[ACTION] Call Tori: Step 3 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}