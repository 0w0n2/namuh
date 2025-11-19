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
  
  // 각도 범위 제한
  newYaw = constrain(newYaw, 60, 120);
  // newPitch = constrain(newPitch, 80, 100); // 안전 함수로 대체됨

  Serial.printf("[IDLE] Performing relative idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);
  neckYawServo.write(newYaw);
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
  Serial.printf("Next idle move in %ldms\n", nextIdleMoveInterval);
}
