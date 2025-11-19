#pragma once

void handleRockAction() {
  unsigned long now = millis();
  const long recoilInterval = 150;
  const long moveInterval = 300;
  
  static int startPitch = 90;

  switch (actionStep) {
    case 0: // 반동 준비 (고개 살짝 들기)
      Serial.println("[ACTION] Rock: Step 0 (Recoil)");
      startPitch = neckPitchServo.read();
      safeWriteNeckPitch(startPitch - 10);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // 앞으로 쿵 찍기
      if (now - actionLastStepTime > recoilInterval) {
        Serial.println("[ACTION] Rock: Step 1 (Move)");
        safeWriteNeckPitch(startPitch + 25);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // 잠시 유지 후 종료
      if (now - actionLastStepTime > moveInterval) {
        Serial.println("[ACTION] Rock: Step 2 (Finish)");
        safeWriteNeckPitch(startPitch); // 원위치
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}