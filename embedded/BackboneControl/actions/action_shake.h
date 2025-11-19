#pragma once

void handleShakeHeadAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격

  // 동작 시작 시의 각도를 저장하기 위한 static 변수
  static int startYaw = 90;

  switch (actionStep) {
    case 0: // Step 0: 시작 (현재 각도 저장 및 좌측 보기)
      Serial.println("Relative 'shake' - Step 1/4");
      startYaw = neckYawServo.read();
      neckYawServo.write(startYaw - 20);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (우측 보기)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'shake' - Step 2/4");
        neckYawServo.write(startYaw + 20);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (좌측 보기)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'shake' - Step 3/4");
        neckYawServo.write(startYaw - 20);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원래 위치로)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'shake' - Step 4/4 (Finish)");
        neckYawServo.write(startYaw);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}