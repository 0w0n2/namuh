#pragma once

// 'scissors'에 대한 머리 움직임
void handleScissorsAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'scissors' - Step 1/2");
      // TODO: '가위'에 어울리는 머리 움직임
      neckYawServo.write(95); // 예: 살짝 갸우뚱
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 300) {
        Serial.println("Non-blocking 'scissors' - Step 2/2 (Finish)");
        neckYawServo.write(90);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}