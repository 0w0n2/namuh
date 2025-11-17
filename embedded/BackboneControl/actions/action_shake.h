#pragma once

void handleShakeHeadAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (좌)
      Serial.println("Non-blocking 'shake' - Step 1/4");
      neckYawServo.write(70);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (우)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 2/4");
        neckYawServo.write(110);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (좌)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 3/4");
        neckYawServo.write(70);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'shake' - Step 4/4 (Finish)");
        neckYawServo.write(90);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}