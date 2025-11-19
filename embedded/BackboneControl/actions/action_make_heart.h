#pragma once

void handleMakeHeartAction() {
  unsigned long now = millis();
  const long stepInterval = 250;
  
  static int startYaw, startPitch, startWaist;

  switch (actionStep) {
    case 0: // 시작: 현재 자세 저장, 하트를 그리기 위해 고개 갸웃
      Serial.println("[ACTION] Make Heart: Step 0");
      startYaw = neckYawServo.read();
      startPitch = neckPitchServo.read();
      startWaist = waistYawServo.read();
      
      safeWriteNeckYaw(startYaw - 15);   // 살짝 오른쪽으로
      safeWriteNeckPitch(startPitch - 15); // 살짝 위로
      
      actionStep = 1;
      actionLastStepTime = now;
      break;

    case 1: // 허리 둠칫 1 (왼쪽)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("[ACTION] Make Heart: Step 1");
        safeWriteWaistYaw(startWaist - 15);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;

    case 2: // 허리 둠칫 2 (오른쪽)
      if (now - actionLastStepTime > (stepInterval + 100)) {
        Serial.println("[ACTION] Make Heart: Step 2");
        safeWriteWaistYaw(startWaist + 15);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;

    case 3: // 원위치
      if (now - actionLastStepTime > (stepInterval + 100)) {
        Serial.println("[ACTION] Make Heart: Step 3 (Finish)");
        safeWriteNeckYaw(startYaw);
        safeWriteNeckPitch(startPitch);
        safeWriteWaistYaw(startWaist);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
      
    case 4: // 완료
      if (now - actionLastStepTime > 300) {
        currentAction = ACTION_NONE;
        detachWaistServo();
      }
      break;
  }
}