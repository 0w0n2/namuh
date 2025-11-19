#pragma once

// targetServoId, targetAngle, moveTimeMs 전역 변수를 사용
void handleSetJointAction() {
  unsigned long now = millis();
  
  static int startAngle = 90;
  static int currentAngle = 90;
  static unsigned long startTime = 0;

  if (actionStep == 0) {
    Serial.printf("[ACTION] Set Joint: servo_id=%d to angle=%d in %dms\n", targetServoId, targetAngle, moveTimeMs);
    
    // 서보 ID에 따라 시작 각도 가져오기
    if (targetServoId == 0) {
      startAngle = neckYawServo.read();
    } else if (targetServoId == 1) {
      startAngle = neckPitchServo.read();
    } else if (targetServoId == 2) {
      startAngle = waistYawServo.read();
    }
    
    startTime = now;
    actionStep = 1;
  }

  if (actionStep == 1) {
    unsigned long elapsedTime = now - startTime;

    if (elapsedTime >= moveTimeMs) {
      currentAngle = targetAngle;
      currentAction = ACTION_NONE; 
    } else {
      float progress = (float)elapsedTime / (float)moveTimeMs;
      currentAngle = startAngle + (int)((targetAngle - startAngle) * progress);
    }

    // 서보 ID에 따라 제어
    if (targetServoId == 0) {
      safeWriteNeckYaw(currentAngle);
    } else if (targetServoId == 1) {
      safeWriteNeckPitch(currentAngle);
    } else if (targetServoId == 2) {
      safeWriteWaistYaw(currentAngle);
    }

    if (currentAction == ACTION_NONE) {
      Serial.println("[ACTION] Set Joint: Finished");
      detachWaistServo();
    }
  }
}