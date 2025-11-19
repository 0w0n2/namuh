#pragma once

void handleHelloAction() {
  unsigned long now = millis();
  const long stepInterval = 300; // 0.3초 간격
  
  // 동작 시작 시의 각도를 저장하기 위한 static 변수
  static int startPitch = 90;
  static int startWaist = 90;

  switch (actionStep) {
    case 0: // Step 0: 시작 (현재 각도 저장, 허리 돌리고 고개 숙이기 1)
      Serial.println("Relative 'hello' - Step 1/4");
      startPitch = neckPitchServo.read(); // 현재 목 각도 저장
      startWaist = waistYawServo.read(); // 현재 허리 각도 저장
      safeWriteWaistYaw(startWaist - 15); // 허리를 왼쪽으로 살짝 돌림
      safeWriteNeckPitch(startPitch + 20); // 현재 위치에서 20도 숙이기
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.3초 대기 후 원래 위치로
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'hello' - Step 2/4");
        safeWriteNeckPitch(startPitch);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.3초 대기 후 고개 숙이기 2
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'hello' - Step 3/4");
        safeWriteNeckPitch(startPitch + 20);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.3초 대기 후 원래 위치로 + 허리도 원위치
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'hello' - Step 4/4 (Finish)");
        safeWriteNeckPitch(startPitch);
        safeWriteWaistYaw(startWaist); // 허리를 원래 위치로
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      detachWaistServo(); // 과열 방지를 위해 허리 서보 전원 차단
      break;
  }
}