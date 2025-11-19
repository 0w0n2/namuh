#pragma once
// #include "globals.h" // 이 줄을 삭제하거나 주석 처리합니다.

// IDLE 모드일 때 주기적으로 호출되는 함수
void performIdleMove() {
  long newYaw = random(75, 105);
  long newPitch = random(85, 95);
  Serial.printf("Performing idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);

  neckYawServo.write(newYaw);
  delay(50);
  neckPitchServo.write(newPitch);
  delay(50);

  // 50% 확률로 허리도 살짝 움직임
  if (random(10) < 5) {
    long newWaistYaw = random(80, 100);
    Serial.printf("Performing idle waist move: Waist Yaw=%ld\n", newWaistYaw);
    waistYawServo.write(newWaistYaw);
  }

  lastIdleMoveTime = millis();
  nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
  Serial.printf("Next idle move in %ldms\n", nextIdleMoveInterval);
}
