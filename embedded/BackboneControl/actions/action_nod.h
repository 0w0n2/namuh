#pragma once

void handleNodAction() {
  unsigned long now = millis();
  const long stepInterval = 300;
  
  static int startPitch = 90;
  static int startWaist = 90;

  switch (actionStep) {
    case 0:
      Serial.println("[ACTION] Nod: Step 0");
      startPitch = neckPitchServo.read();
      startWaist = waistYawServo.read();
      safeWriteNeckPitch(startPitch + 20);
      safeWriteWaistYaw(startWaist - 5);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Nod: Step 1");
        safeWriteNeckPitch(startPitch);
        safeWriteWaistYaw(startWaist);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Nod: Step 2");
        safeWriteNeckPitch(startPitch + 20);
        safeWriteWaistYaw(startWaist - 5);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3:
       if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Nod: Step 3 (Finish)");
        safeWriteNeckPitch(startPitch);
        safeWriteWaistYaw(startWaist);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4:
      currentAction = ACTION_NONE;
      detachWaistServo();
      break;
  }
}