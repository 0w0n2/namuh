#pragma once

#include "globals.h" // 전역 변수 사용을 위해 포함

// ===== 함수 전방 선언 (Forward Declarations) =====
void moveInitPose();
void handleCommand();
void initServos();
void safeWriteNeckPitch(int angle);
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

// ===== 핵심 서보 유틸리티 함수 =====

// setup()에서 호출할 서보 초기화 함수
void initServos() {
  neckYawServo.attach(SERVO_PIN_NECK_YAW);
  neckPitchServo.attach(SERVO_PIN_NECK_PITCH);
  waistYawServo.attach(SERVO_PIN_WAIST_YAW);
  Serial.printf("[INIT] Neck Yaw Servo attached to pin %d\n", SERVO_PIN_NECK_YAW);
  Serial.printf("[INIT] Neck Pitch Servo attached to pin %d\n", SERVO_PIN_NECK_PITCH);
  Serial.printf("[INIT] Waist Yaw Servo attached to pin %d\n", SERVO_PIN_WAIST_YAW);
  moveInitPose();
}

// 초기 자세로 이동
void moveInitPose() {
  Serial.println("[INIT] Moving to initial pose... (90 degree)");
  neckYawServo.write(90);
  safeWriteNeckPitch(90);
  waistYawServo.write(90);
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