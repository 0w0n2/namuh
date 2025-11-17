#pragma once

// 'make_hug'에 대한 머리 움직임
void handleMakeHugAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'make_hug' - Step 1/2");
      // TODO: '허그'에 어울리는 머리 움직임
      waistYawServo.write(80); // 예: 허리를 살짝 돌리기
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 500) {
        Serial.println("Non-blocking 'make_hug' - Step 2/2 (Finish)");
        waistYawServo.write(90); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}