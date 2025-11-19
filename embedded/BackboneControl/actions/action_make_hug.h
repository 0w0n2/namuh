#pragma once

// 'make_hug'에 대한 머리 움직임 (상대 위치 기반)
void handleMakeHugAction() {
  unsigned long now = millis();
  static int startWaistYaw = 90;

  switch (actionStep) {
    case 0:
      Serial.println("Relative 'make_hug' - Step 1/2");
      startWaistYaw = waistYawServo.read();
      waistYawServo.write(startWaistYaw - 10); // 허리를 살짝 돌리기
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 500) {
        Serial.println("Relative 'make_hug' - Step 2/2 (Finish)");
        waistYawServo.write(startWaistYaw); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}