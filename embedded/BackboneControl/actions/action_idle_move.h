#pragma once
// #include "globals.h

// IDLE 모드일 때 주기적으로 호출되는 함수 (상대 위치 기반)
void performIdleMove() {
  // 현재 각도를 기준으로 랜덤하게 움직일 목표 각도 설정
  int currentYaw = neckYawServo.read();
  int currentPitch = neckPitchServo.read();
  int currentWaistYaw = waistYawServo.read();

  long newYaw = currentYaw + random(-15, 16); // 현재 위치에서 -15 ~ +15도 범위
  long newPitch = currentPitch + random(-5, 6);   // 현재 위치에서 -5 ~ +5도 범위
  
  // 각도 범위 제한 - 이제 안전 함수가 담당
  // newYaw = constrain(newYaw, 60, 120);

  Serial.printf("[IDLE] Performing relative idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);
  safeWriteNeckYaw(newYaw);
  safeWriteNeckPitch(newPitch);

  // 50% 확률로 허리도 살짝 움직임
  if (random(10) < 5) {
    long newWaistYaw = currentWaistYaw + random(-10, 11);
    newWaistYaw = constrain(newWaistYaw, 70, 110);
    Serial.printf("[IDLE] Performing relative idle waist move: Waist Yaw=%ld\n", newWaistYaw);
    waistYawServo.write(newWaistYaw);
  }

  lastIdleMoveTime = millis();
  nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
  
  // 2. 랜덤한 움직임 선택
  int moveType = random(0, 4); // 0, 1, 2, 3 중 하나
  
  int targetYaw, targetPitch, targetWaistYaw;

  switch (moveType) {
    case 0: // 목 움직임
      targetYaw = currentYaw + random(-15, 16);
      targetPitch = currentPitch + random(-5, 6);
      safeWriteNeckYaw(targetYaw);
      safeWriteNeckPitch(targetPitch);
      Serial.printf("[IDLE] Performing relative idle neck move: Yaw=%ld, Pitch=%ld\n", targetYaw, targetPitch);
      break;
    case 1: // 허리 움직임
      targetWaistYaw = waistYawServo.read() + random(-10, 11);
      safeWriteWaistYaw(targetWaistYaw);
      Serial.printf("[IDLE] Performing relative idle waist move: Waist Yaw=%ld\n", targetWaistYaw);
      break;
    case 2: // 정면 보기
      moveInitPose();
      Serial.println("[IDLE] Looking forward");
      break;
    case 3: // 허리 돌리기
      int targetWaistYaw = random(75, 106); // 75-105
      safeWriteWaistYaw(targetWaistYaw);
      Serial.printf("[IDLE] Turning waist (Waist Yaw: %d)\n", targetWaistYaw);
      break;
  }
}
