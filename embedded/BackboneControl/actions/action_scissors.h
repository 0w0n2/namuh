#pragma once

void handleScissorsAction() {
  unsigned long now = millis();
  const long recoilInterval = 150;
  const long moveInterval = 300;
  
  static int startWaist = 90;

  switch (actionStep) {
    case 0: // 반동 준비
      Serial.println("[ACTION] Scissors: Step 0 (Recoil)");
      startWaist = waistYawServo.read();
      safeWriteWaistYaw(startWaist + 15); // 오른쪽으로 살짝
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // 왼쪽으로 확 틀기
      if (now - actionLastStepTime > recoilInterval) {
        Serial.println("[ACTION] Scissors: Step 1 (Move)");
        safeWriteWaistYaw(startWaist - 30); // 왼쪽 끝으로
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // 잠시 유지 후 종료
      if (now - actionLastStepTime > moveInterval) {
        Serial.println("[ACTION] Scissors: Step 2 (Finish)");
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}