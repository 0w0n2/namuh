#pragma once
// #include "globals.h

void performIdleMove() {
  if (isMoving()) return; // 애니메이션 중에는 IDLE 동작 실행 안함

  // 1. 타이머 체크
  unsigned long now = millis();
  if (now - lastIdleMoveTime < nextIdleMoveInterval) {
    return;
  }
  
  lastIdleMoveTime = now;
  nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
  
  // 2. 랜덤한 움직임 선택
  int moveType = random(0, 3); // 0, 1, 2
  
  float targetYaw, targetPitch, targetWaistYaw;

  switch (moveType) {
    case 0: // 목 움직임
      targetYaw = servoAnims[0].currentAngle + random(-15, 16);
      targetPitch = servoAnims[1].currentAngle + random(-10, 11);
      moveTo(0, targetYaw, 1500);
      moveTo(1, targetPitch, 1500);
      Serial.printf("[IDLE] Smooth neck move -> Yaw: %.1f, Pitch: %.1f\n", targetYaw, targetPitch);
      break;
    case 1: // 허리 움직임
      targetWaistYaw = servoAnims[2].currentAngle + random(-15, 16);
      moveTo(2, targetWaistYaw, 2000);
      Serial.printf("[IDLE] Smooth waist move -> Waist: %.1f\n", targetWaistYaw);
      break;
    case 2: // 정면 보기
      moveInitPose();
      Serial.println("[IDLE] Smoothly moving to init pose");
      break;
  }
}
