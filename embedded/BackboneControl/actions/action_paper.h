#pragma once

// 'paper'에 대한 머리 움직임
void handlePaperAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'paper' - Step 1/2");
      // TODO: '보'에 어울리는 머리 움직임
      neckYawServo.write(85); // 예: 살짝 갸우뚱 (반대)
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 300) {
        Serial.println("Non-blocking 'paper' - Step 2/2 (Finish)");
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