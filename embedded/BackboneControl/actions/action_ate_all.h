#pragma once

// 'ate_all'에 대한 머리 움직임 (상대 위치 기반)
void handleAteAllAction() {
  unsigned long now = millis();
  static int startPitch = 90;

  switch (actionStep) {
    case 0:
      Serial.println("Relative 'ate_all' - Step 1/2");
      startPitch = neckPitchServo.read();
      safeWriteNeckPitch(startPitch + 10); // 살짝 끄덕
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1:
      if (now - actionLastStepTime > 400) {
        Serial.println("Relative 'ate_all' - Step 2/2 (Finish)");
        safeWriteNeckPitch(startPitch); // 원위치
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2:
      currentAction = ACTION_NONE;
      break;
  }
}