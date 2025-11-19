#pragma once

// "call_tori" 명령을 처리하는 비동기 함수 (상대 위치 기반)
void handleCallToriAction() {
  unsigned long now = millis();

  // 시작 각도를 저장하기 위한 static 변수
  static int startWaistYaw = 90;
  static int startNeckYaw = 90;
  static int startNeckPitch = 90;

  switch (actionStep) {
    case 0: // Step 0: 시작 (현재 각도 저장 및 허리 왼쪽으로)
      Serial.println("Relative Call Tori - Step 1/5: Look Left");
      startWaistYaw = waistYawServo.read();
      startNeckYaw = neckYawServo.read();
      startNeckPitch = neckPitchServo.read();
      
      waistYawServo.write(startWaistYaw + 20);
      actionStep = 1;
      actionLastStepTime = now;
      break;

    case 1: // Step 1: 0.5초 후 허리 오른쪽으로
      if (now - actionLastStepTime > 500) {
        Serial.println("Relative Call Tori - Step 2/5: Look Right");
        waistYawServo.write(startWaistYaw - 20);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;

    case 2: // Step 2: 1초 후 허리 중앙으로
      if (now - actionLastStepTime > 1000) {
        Serial.println("Relative Call Tori - Step 3/5: Center Waist");
        waistYawServo.write(startWaistYaw);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;

    case 3: // Step 3: 0.5초 후 고개 갸우뚱
      if (now - actionLastStepTime > 500) {
        Serial.println("Relative Call Tori - Step 4/5: Tilt Head");
        neckYawServo.write(startNeckYaw + 10);
        safeWriteNeckPitch(startNeckPitch - 10);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;

    case 4: // Step 4: 1.3초 후 모든 것 원위치 및 종료
      if (now - actionLastStepTime > 1300) {
        Serial.println("Relative Call Tori - Step 5/5: Finish");
        waistYawServo.write(startWaistYaw);
        neckYawServo.write(startNeckYaw);
        safeWriteNeckPitch(startNeckPitch);
        currentAction = ACTION_NONE; // 동작 완료
        actionStep = 0;
      }
      break;
  }
}