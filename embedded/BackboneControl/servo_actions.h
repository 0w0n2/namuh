#pragma once

#include "globals.h" // 전역 변수 사용을 위해 포함
#include "config.h"

// ===== 함수 전방 선언 (Forward Declarations) =====
void moveInitPose();
void handleCommand();
void initServos();
void attachAllServos();
void detachWaistServo();
void safeWriteNeckPitch(int angle);
void safeWriteNeckYaw(int angle);
void safeWriteWaistYaw(int angle);
void handleHelloAction();
void handleNodAction();
void handleShakeHeadAction();
void handleMakeHeartAction();
void handleMakeHugAction();
void handleScissorsAction();
void handleRockAction();
void handlePaperAction();
void handleAteAllAction();
void handleSetJointAction();
void handleCallToriAction();
void handleTrackingAction();

// ===== 서보 상태 관리 (read() 대신 사용) =====
// float를 사용하여 미세한 움직임을 누적시킵니다.
float currentNeckYaw = 90.0;
float currentNeckPitch = 90.0;

// ===== 핵심 서보 유틸리티 함수 =====

// setup()에서 호출할 서보 초기화 함수
void initServos() {
  Serial.println("[INIT] Attaching all servos...");
  attachAllServos();
  
  moveInitPose();
  delay(500); // 서보가 초기 위치로 이동할 시간을 줍니다.

  Serial.println("[INIT] Detaching waist servo to prevent overheating...");
  detachWaistServo();
}

// 모든 서보의 전원을 인가하는 함수
void attachAllServos() {
  if (!neckYawServo.attached()) neckYawServo.attach(SERVO_PIN_NECK_YAW);
  if (!neckPitchServo.attached()) neckPitchServo.attach(SERVO_PIN_NECK_PITCH);
  if (!waistYawServo.attached()) waistYawServo.attach(SERVO_PIN_WAIST_YAW);
}

// 허리 서보의 전원만 차단하는 함수
void detachWaistServo() {
  if (waistYawServo.attached()) waistYawServo.detach();
}

// 초기 자세로 이동
void moveInitPose() {
  attachAllServos(); // 움직이기 전에 항상 서보 전원을 확인하고 인가합니다.
  Serial.println("[INIT] Moving to initial pose... (90 degree)");
  safeWriteNeckYaw(90);
  safeWriteNeckPitch(90);
  safeWriteWaistYaw(90);
}

// ===== 안전 장치(Safety Features) =====
// 서보의 물리적 한계를 넘어선 명령을 막는 함수
void safeWriteNeckPitch(int angle) {
  // config.h에 정의된 최소/최대 각도로 값을 제한
  int constrainedAngle = constrain(angle, SERVO_NECK_PITCH_MIN, SERVO_NECK_PITCH_MAX);
  
  // 만약 요청된 각도가 제한 범위를 벗어났다면, 경고 로그를 출력
  if (angle != constrainedAngle) {
    Serial.printf("[SAFETY] Neck Pitch angle %d was constrained to %d (valid range: %d-%d)\n", angle, constrainedAngle, SERVO_NECK_PITCH_MIN, SERVO_NECK_PITCH_MAX);
  }
  
  neckPitchServo.write(constrainedAngle);
}

// Yaw 서보를 위한 안전 장치
void safeWriteNeckYaw(int angle) {
  int constrainedAngle = constrain(angle, SERVO_NECK_YAW_MIN, SERVO_NECK_YAW_MAX);
  if (angle != constrainedAngle) {
    Serial.printf("[SAFETY] Neck Yaw angle %d was constrained to %d (valid range: %d-%d)\n", angle, constrainedAngle, SERVO_NECK_YAW_MIN, SERVO_NECK_YAW_MAX);
  }
  neckYawServo.write(constrainedAngle);
}

// Waist 서보를 위한 안전 장치
void safeWriteWaistYaw(int angle) {
  int constrainedAngle = constrain(angle, SERVO_WAIST_YAW_MIN, SERVO_WAIST_YAW_MAX);
  if (angle != constrainedAngle) {
    Serial.printf("[SAFETY] Waist Yaw angle %d was constrained to %d (valid range: %d-%d)\n", angle, constrainedAngle, SERVO_WAIST_YAW_MIN, SERVO_WAIST_YAW_MAX);
  }
  waistYawServo.write(constrainedAngle);
}

// ===== 액션 라우터 =====
// loop()에서 호출되며, 현재 액션에 따라 분기
void handleCommand() {
  lastCommandTime = millis(); // 타임아웃 갱신

  switch (currentAction) {
    case ACTION_HELLO:
      handleHelloAction();
      break;
    case ACTION_NOD:
      handleNodAction();
      break;
    case ACTION_SHAKE:
      handleShakeHeadAction();
      break;
    case ACTION_MAKE_HEART:
      handleMakeHeartAction();
      break;
    case ACTION_MAKE_HUG:
      handleMakeHugAction();
      break;
    case ACTION_SCISSORS:
      handleScissorsAction();
      break;
    case ACTION_ROCK:
      handleRockAction();
      break;
    case ACTION_PAPER:
      handlePaperAction();
      break;
    case ACTION_ATE_ALL:
      handleAteAllAction();
      break;
    case ACTION_CALL_TORI: 
      handleCallToriAction();
      break;
    case ACTION_SET_JOINT:
      handleSetJointAction();
      break;
    case ACTION_TRACKING: 
      handleTrackingAction();
      break;
    case ACTION_NONE:
    default:
      break;
  }
}

// ===== 개별 동작 구현부 =====
#include "actions/action_idle_move.h"

#include "actions/action_hello.h"
#include "actions/action_nod.h"
#include "actions/action_shake.h"
#include "actions/action_make_heart.h"
#include "actions/action_make_hug.h"
#include "actions/action_scissors.h"
#include "actions/action_rock.h"
#include "actions/action_paper.h"
#include "actions/action_ate_all.h"
#include "actions/action_set_joint.h"

#include "actions/action_call_tori.h"

#include "actions/action_face_tracking.h"