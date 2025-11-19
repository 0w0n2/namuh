#pragma once

void handleMakeHugAction() {
  unsigned long now = millis();
  const long stepInterval = 150; // nod보다 빠르게
  
  static int startPitch = 90;

  switch (actionStep) {
    case 0:
    case 2:
    case 4:
      if (actionStep == 0) {
        Serial.println("[ACTION] Make Hug: Step 0");
        startPitch = neckPitchServo.read();
      }
      safeWriteNeckPitch(startPitch + 15);
      actionStep++;
      actionLastStepTime = now;
      break;

    case 1:
    case 3:
      if (now - actionLastStepTime > stepInterval) {
        safeWriteNeckPitch(startPitch);
        actionStep++;
        actionLastStepTime = now;
      }
      break;
      
    case 5:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Make Hug: Step 5 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}