#pragma once
// #include "globals.h

void performIdleMove() {
  if (isMoving()) return; // 애니메이션이 진행 중이면 IDLE 동작을 실행하지 않습니다.

  // 1. 타이머를 확인합니다.
  unsigned long now = millis();
  if (now - lastIdleMoveTime < nextIdleMoveInterval) {
    return;
  }
  
  lastIdleMoveTime = now;
  // 동작 사이의 간격을 더 길고 불규칙하게 설정하여 자연스러움을 더합니다.
  nextIdleMoveInterval = random(5000, 12000); 
  
  // 2. 다양한 IDLE 동작 중 하나를 무작위로 선택합니다.
  int moveType = random(0, 5);
  
  float targetYaw, targetPitch, targetWaistYaw;
  unsigned long duration = random(1800, 3000); // 동작 시간을 무작위로 설정

  switch (moveType) {
    case 0: // 왼쪽을 바라보는 동작
      Serial.println("[IDLE] Glancing left...");
      targetWaistYaw = random(SERVO_WAIST_YAW_MIN, SERVO_WAIST_YAW_INIT);
      targetYaw = targetWaistYaw - random(10, 25);
      moveTo(2, targetWaistYaw, duration);
      moveTo(0, targetYaw, duration - 200); // 목이 허리보다 살짝 빨리 도착
      break;

    case 1: // 오른쪽을 바라보는 동작
      Serial.println("[IDLE] Glancing right...");
      targetWaistYaw = random(SERVO_WAIST_YAW_INIT, SERVO_WAIST_YAW_MAX);
      targetYaw = targetWaistYaw + random(10, 25);
      moveTo(2, targetWaistYaw, duration);
      moveTo(0, targetYaw, duration - 200);
      break;
      
    case 2: // 호기심을 갖고 위를 보는 동작
      Serial.println("[IDLE] Looking up curiously...");
      targetPitch = random(SERVO_NECK_PITCH_MIN, SERVO_NECK_PITCH_INIT - 5);
      targetYaw = servoAnims[0].currentAngle + random(-15, 15);
      moveTo(1, targetPitch, duration / 2);
      moveTo(0, targetYaw, duration / 2);
      break;

    case 3: // 무언가를 살피듯 아래를 보는 동작
      Serial.println("[IDLE] Looking down...");
      targetPitch = random(SERVO_NECK_PITCH_INIT + 5, SERVO_NECK_PITCH_MAX);
      moveTo(1, targetPitch, duration);
      break;
      
    case 4: // 초기 자세로 돌아가 자세를 가다듬는 동작
      Serial.println("[IDLE] Resetting to initial pose...");
      moveInitPose();
      break;
  }
}
