#pragma once
#include "../config.h"
#include "../utils/action_utils.h"

void handleRockAction() {
  static const char* ACTION_NAME = "Rock (Smooth)";

  static float startPitch;
  static unsigned long delayStartTime;

  switch (actionStep) {
    case 0:  
      startActionDelay(ACTION_NAME, delayStartTime, actionStep);
      break;
    case 1:  // 대기 후 반동 준비
      if (millis() - delayStartTime >= MEDIAPIPE_ACTION_DELAY) {
        logActionStep(ACTION_NAME, "Step 0");
        startPitch = servoAnims[1].currentAngle;
        moveTo(0, SERVO_NECK_YAW_INIT, 300);    // 목 회전을 초기 각도로 고정
        moveTo(1, SERVO_NECK_PITCH_INIT, 300);  // 목 상하를 초기 각도로 고정
        moveTo(2, SERVO_WAIST_YAW_INIT, 300);   // 허리 회전을 초기 각도로 고정
        actionStep = 2;
      }
      break;
    case 2:  // 아래로 쿵 찍기
      if (!isMoving()) {
        logActionStep(ACTION_NAME, "Step 1");
        moveTo(1, startPitch + 25, 300);  // 아래로 강하게
        actionStep = 3;
      }
      break;
    case 3:  // 원위치로 복귀
      if (!isMoving()) {
        logActionStep(ACTION_NAME, "Step 2");
        moveTo(1, startPitch, 300);
        actionStep = 4;
      }
      break;
    case 4:  // 종료
      if (!isMoving()) {
        logActionStep(ACTION_NAME, "Step 3 (Finish)");
        finishAction();
      }
      break;
  }
}