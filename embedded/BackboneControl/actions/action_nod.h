#pragma once

void handleNodAction() {
  unsigned long now = millis();
  const long stepInterval = 400; // 0.4초 간격
  
  // 동작 시작 시의 각도를 저장하기 위한 static 변수
  static int startPitch = 90;

  switch (actionStep) {
    case 0: // Step 0: 시작 (현재 각도 저장 및 숙이기 1)
      Serial.println("Relative 'nod' - Step 1/4");
      startPitch = neckPitchServo.read();
      safeWriteNeckPitch(startPitch + 10);
      actionStep = 1;
      actionLastStepTime = now;
      break;
    case 1: // Step 1: 0.4초 대기 후 (숙이기 2)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'nod' - Step 2/4");
        safeWriteNeckPitch(startPitch - 10);
        actionStep = 2;
        actionLastStepTime = now;
      }
      break;
    case 2: // Step 2: 0.4초 대기 후 (숙이기 1)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'nod' - Step 3/4");
        safeWriteNeckPitch(startPitch + 10);
        actionStep = 3;
        actionLastStepTime = now;
      }
      break;
    case 3: // Step 3: 0.4초 대기 후 (원래 위치로)
      if (now - actionLastStepTime > stepInterval) {
        Serial.println("Relative 'nod' - Step 4/4 (Finish)");
        safeWriteNeckPitch(startPitch);
        actionStep = 4;
        actionLastStepTime = now;
      }
      break;
    case 4: // Step 4: 완료
      currentAction = ACTION_NONE; // 동작 완료
      break;
  }
}