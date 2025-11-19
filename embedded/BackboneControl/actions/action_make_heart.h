#pragma once

// 'make_heart'에 대한 머리 움직임 (상대 위치 기반)
void handleMakeHeartAction() {
  unsigned long now = millis();
  static int startPitch = 90;

  switch (actionStep) {
    case 0:
      Serial.println("Relative 'make_heart' - Step 1/2");
      startPitch = neckPitchServo.read();
      safeWriteNeckPitch(startPitch - 10); // 살짝 숙이기
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 500) { // 0.5초 대기
        Serial.println("Relative 'make_heart' - Step 2/2 (Finish)");
        safeWriteNeckPitch(startPitch); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}