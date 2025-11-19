#pragma once

// 'scissors'에 대한 머리 움직임 (상대 위치 기반)
void handleScissorsAction() {
  unsigned long now = millis();
  static int startYaw = 90;
  
  switch (actionStep) {
    case 0:
      Serial.println("Relative 'scissors' - Step 1/2");
      startYaw = neckYawServo.read();
      neckYawServo.write(startYaw + 5); // 살짝 갸우뚱
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 300) {
        Serial.println("Relative 'scissors' - Step 2/2 (Finish)");
        neckYawServo.write(startYaw);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}