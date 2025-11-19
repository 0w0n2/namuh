#pragma once

void handleShakeHeadAction() {
  unsigned long now = millis();
  const long stepInterval = 250; 
  
  static int startYaw = 90;
  static int startWaist = 90;

  switch (actionStep) {
    case 0:
      Serial.println("[ACTION] Shake: Step 0");
      startYaw = neckYawServo.read();
      startWaist = waistYawServo.read();
      safeWriteNeckYaw(startYaw - 30);
      safeWriteWaistYaw(startWaist - 10);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Shake: Step 1");
        safeWriteNeckYaw(startYaw + 30);
        safeWriteWaistYaw(startWaist + 10);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Shake: Step 2");
        safeWriteNeckYaw(startYaw);
        safeWriteWaistYaw(startWaist);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Shake: Step 3 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}