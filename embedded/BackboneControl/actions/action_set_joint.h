#pragma once

// targetServoId, targetAngle, moveTimeMs 전역 변수를 사용
void handleSetJointAction() {
  if (actionStep == 0) {
    Servo* targetServo = nullptr;
    if (targetServoId == 1) targetServo = &neckYawServo;
    else if (targetServoId == 2) targetServo = &neckPitchServo;
    else if (targetServoId == 3) targetServo = &waistYawServo;

    if (targetServo) {
      int currentAngle = targetServo->read();
      int steps = max(1, moveTimeMs / 20); // 20ms 간격으로 움직임
      float stepSize = (float)(targetAngle - currentAngle) / steps;

      Serial.printf("Set Joint Action: Servo %d from %d to %d in %dms (%d steps)\n", targetServoId, currentAngle, targetAngle, moveTimeMs, steps);

      for (int i = 1; i <= steps; ++i) {
        int nextAngle = currentAngle + (stepSize * i);
        if (targetServoId == 2) {
          safeWriteNeckPitch(nextAngle);
        } else {
          targetServo->write(nextAngle);
        }
        delay(20);
      }
      // write()는 마지막 위치를 기억하므로 루프 후 최종 위치 보정
      if (targetServoId == 2) {
        safeWriteNeckPitch(targetAngle);
      } else {
        targetServo->write(targetAngle); 
      }
    }
    
    // 이 액션은 한 번에 끝나므로 바로 완료 처리
    currentAction = ACTION_NONE;
    actionStep = 0;
  }
}