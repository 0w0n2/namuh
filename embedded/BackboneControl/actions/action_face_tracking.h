#pragma once

void handleTrackingAction() {
  // Yaw (좌우): 반대로 뒤집음
  int DIR_YAW = -1;    
  
  // Pitch (상하): 반대로 뒤집음
  int DIR_PITCH = -1; 
  // ----------------------------------------------------------

  // 업데이트 주기 관리
  static unsigned long lastTrackingUpdateTime = 0;
  const unsigned int trackingUpdateInterval = 30; 
  
  unsigned long now = millis();
  if (now - lastTrackingUpdateTime < trackingUpdateInterval) {
    return;
  }
  lastTrackingUpdateTime = now;

  // 오차 계산
  float errorX = trackingTargetX - 0.5;
  float errorY = trackingTargetY - 0.5;

  float deadzone = 0.04; 
  float speedGain = 2.5; 

  // 3. Yaw 제어 (좌우)
  if (abs(errorX) > deadzone) {
    servoAnims[0].currentAngle += (errorX * DIR_YAW * speedGain * 5.0);
  }

  // 4. Pitch 제어 (상하)
  if (abs(errorY) > deadzone) {
    servoAnims[1].currentAngle += (errorY * DIR_PITCH * speedGain * 5.0);
  }

  // 5. 각도 제한
  if (servoAnims[0].currentAngle < SERVO_NECK_YAW_MIN) servoAnims[0].currentAngle = SERVO_NECK_YAW_MIN;
  if (servoAnims[0].currentAngle > SERVO_NECK_YAW_MAX) servoAnims[0].currentAngle = SERVO_NECK_YAW_MAX;
  
  if (servoAnims[1].currentAngle < SERVO_NECK_PITCH_MIN) servoAnims[1].currentAngle = SERVO_NECK_PITCH_MIN;
  if (servoAnims[1].currentAngle > SERVO_NECK_PITCH_MAX) servoAnims[1].currentAngle = SERVO_NECK_PITCH_MAX;

  // 6. 정수 변환 및 서보 출력
  int nextYaw = (int)servoAnims[0].currentAngle;
  int nextPitch = (int)servoAnims[1].currentAngle;

  safeWriteNeckYaw(nextYaw);
  safeWriteNeckPitch(nextPitch);

  // 7. 디버깅 로그 (제대로 따라오는지 확인용)
  // Serial.printf("[TRACK] Target(%.2f, %.2f) -> Servo(%d, %d)\n", trackingTargetX, trackingTargetY, nextYaw, nextPitch);
}