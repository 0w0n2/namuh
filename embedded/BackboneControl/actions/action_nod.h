#pragma once

void handleNodAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (숙이기 1)
      Serial.println("Non-blocking 'nod' - Step 1/4");
      neckPitchServo.write(100);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (숙이기 2)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 2/4");
        neckPitchServo.write(80);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (숙이기 1)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 3/4");
        neckPitchServo.write(100);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'nod' - Step 4/4 (Finish)");
        neckPitchServo.write(90);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}