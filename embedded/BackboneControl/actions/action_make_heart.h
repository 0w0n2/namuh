#pragma once

// 'make_heart'에 대한 머리 움직임
void handleMakeHeartAction() {
  unsigned long now = millis();
  switch (actionStep) {
    case 0:
      Serial.println("Non-blocking 'make_heart' - Step 1/2");
      // TODO: 여기에 '하트'에 어울리는 머리 움직임 (Yaw/Pitch/Waist)을 설계하세요.
      neckPitchServo.write(80); // 예: 살짝 숙이기
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 500) { // 0.5초 대기
        Serial.println("Non-blocking 'make_heart' - Step 2/2 (Finish)");
        neckPitchServo.write(90); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}