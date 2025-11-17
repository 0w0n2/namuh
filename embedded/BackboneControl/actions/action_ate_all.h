#pragma once

// 'ate_all'에 대한 머리 움직임
void handleAteAllAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'ate_all' - Step 1/2");
      // TODO: '다 먹었어'에 어울리는 머리 움직임 (예: 만족스러운 끄덕임)
      neckPitchServo.write(80); // 끄덕
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 400) {
        Serial.println("Non-blocking 'ate_all' - Step 2/2 (Finish)");
        neckPitchServo.write(90); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}