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

  // Yaw 제어 (좌우)
  if (abs(errorX) > deadzone) {
    currentNeckYaw += (errorX * DIR_YAW * speedGain * 5.0);
  }

  // Pitch 제어 (상하)
  if (abs(errorY) > deadzone) {
    currentNeckPitch += (errorY * DIR_PITCH * speedGain * 5.0);
  }

  // 각도 제한
  if (currentNeckYaw < SERVO_NECK_YAW_MIN) currentNeckYaw = SERVO_NECK_YAW_MIN;
  if (currentNeckYaw > SERVO_NECK_YAW_MAX) currentNeckYaw = SERVO_NECK_YAW_MAX;
  
  if (currentNeckPitch < SERVO_NECK_PITCH_MIN) currentNeckPitch = SERVO_NECK_PITCH_MIN;
  if (currentNeckPitch > SERVO_NECK_PITCH_MAX) currentNeckPitch = SERVO_NECK_PITCH_MAX;

  // 정수 변환 및 서보 출력
  int nextYaw = (int)currentNeckYaw;
  int nextPitch = (int)currentNeckPitch;

  neckYawServo.write(nextYaw);
  neckPitchServo.write(nextPitch);

  // Serial.printf("[TRACK] Target(%.2f, %.2f) -> Servo(%d, %d)\n", trackingTargetX, trackingTargetY, nextYaw, nextPitch);
}