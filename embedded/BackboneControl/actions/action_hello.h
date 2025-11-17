#pragma once

void handleHelloAction() {
  unsigned long now = millis();
  const long stepInterval = 300; // 0.3초 간격

  switch (actionStep) {
    case 0: // Step 0: 시작 (고개 숙이기 1)
      Serial.println("Non-blocking 'hello' - Step 1/4");
      neckPitchServo.write(110);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.3초 대기 후 고개 들기
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 2/4");
        neckPitchServo.write(90);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.3초 대기 후 고개 숙이기 2
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 3/4");
        neckPitchServo.write(110);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.3초 대기 후 고개 들기 (원위치)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Non-blocking 'hello' - Step 4/4 (Finish)");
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