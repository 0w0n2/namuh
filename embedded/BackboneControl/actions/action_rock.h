#pragma once

// 'rock'에 대한 머리 움직임
void handleRockAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'rock' - Step 1/2");
      // TODO: '바위'에 어울리는 머리 움직임
      neckPitchServo.write(85); // 예: 살짝 끄덕
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 300) {
        Serial.println("Non-blocking 'rock' - Step 2/2 (Finish)");
        neckPitchServo.write(90);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}