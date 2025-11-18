#pragma once

// "call_tori" 명령을 처리하는 비동기 함수
void handleCallToriAction() {
  unsigned long now = millis();

  switch (actionStep) {
    case 0: // Step 0: 시작 (허리 왼쪽으로)
      Serial.println("Call Tori Action - Step 1/5: Look Left");
      waistYawServo.write(110);
      actionStep = 1;
      actionLastStepTime = now;
      break;

    case 1: // Step 1: 0.5초 후 허리 오른쪽으로
      if (now - actionLastStepTime > 500) {
        Serial.println("Call Tori Action - Step 2/5: Look Right");
        waistYawServo.write(70);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;

    case 2: // Step 2: 1초 후 허리 중앙으로
      if (now - actionLastStepTime > 1000) {
        Serial.println("Call Tori Action - Step 3/5: Center Waist");
        waistYawServo.write(90);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;

    case 3: // Step 3: 0.5초 후 고개 갸우뚱
      if (now - actionLastStepTime > 500) {
        Serial.println("Call Tori Action - Step 4/5: Tilt Head");
        neckYawServo.write(100);
        neckPitchServo.write(80);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;

    case 4: // Step 4: 1.3초 후 모든 것 원위치 및 종료
      if (now - actionLastStepTime > 1300) {
        Serial.println("Call Tori Action - Step 5/5: Finish");
        moveInitPose(); // servo_actions.h 에 있는 초기화 함수
        currentAction = ACTION_NONE; // 동작 완료
        actionStep = 0;
      }
      break;
  }
}