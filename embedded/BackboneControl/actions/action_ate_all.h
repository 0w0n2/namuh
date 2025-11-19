#pragma once

void handleAteAllAction() {
  unsigned long now = millis();
  const long stepInterval = 500; // 만족스럽게 천천히
  
  static int startPitch = 90;

  switch (actionStep) {
    case 0:
      Serial.println("[ACTION] Ate All: Step 0");
      startPitch = neckPitchServo.read();
      safeWriteNeckPitch(startPitch + 25); // 깊게 끄덕
      actionStep = 1;
      actionLastStepTime = now;
      break;

    case 1:
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Ate All: Step 1");
        safeWriteNeckPitch(startPitch); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
      
    case 2:
      if (now - actionLastStepTime > stepInterval) {
         Serial.println("[ACTION] Ate All: Step 2 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}