#pragma once
#include "globals.h" // 전역 변수 사용을 위해 포함

// ===== Forward Declarations =====
void moveInitPose();
void performIdleMove();
void handleCommand();
void initServos();
void handleHelloAction();
void handleNodAction();
void handleShakeHeadAction();
void handleMakeHeartAction();
void handleMakeHugAction();
void handleScissorsAction();
void handleRockAction();
void handlePaperAction();
void handleAteAllAction();
void handleSetJointAction()
void handleCallToriAction();

// ===== 핵심 서보 유틸리티 함수 =====

// setup()에서 호출할 서보 초기화 함수
void initServos() {
  neckYawServo.attach(SERVO_PIN_NECK_YAW);
  neckPitchServo.attach(SERVO_PIN_NECK_PITCH);
  waistYawServo.attach(SERVO_PIN_WAIST_YAW);
  Serial.printf("Neck Yaw Servo attached to pin %d\n", SERVO_PIN_NECK_YAW);
  Serial.printf("Neck Pitch Servo attached to pin %d\n", SERVO_PIN_NECK_PITCH);
  Serial.printf("Waist Yaw Servo attached to pin %d\n", SERVO_PIN_WAIST_YAW);
  moveInitPose();
}

// 초기 자세로 이동
void moveInitPose() {
  Serial.println("Moving to initial pose... (90 degree)");
  neckYawServo.write(90);
  neckPitchServo.write(90);
  waistYawServo.write(90);
}

// idle 시 움직임 함수
void performIdleMove() {
  long newYaw = random(75, 105);
  long newPitch = random(85, 95);
  Serial.printf("Performing idle move: Yaw=%ld, Pitch=%ld\n", newYaw, newPitch);

  neckYawServo.write(newYaw);
  delay(50);
  neckPitchServo.write(newPitch);
  delay(50);

  if (random(10) < 5) {
    long newWaistYaw = random(80, 100);
    Serial.printf("Performing idle waist move: Waist Yaw=%ld\n", newWaistYaw);
    waistYawServo.write(newWaistYaw);
  }

  lastIdleMoveTime = millis();
  nextIdleMoveInterval = random(idleMinInterval, idleMaxInterval + 1);
  Serial.printf("Next idle move in %ldms\n", nextIdleMoveInterval);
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
    case ACTION_NONE:
    default:
      break;
  }
}

// ===== 개별 동작 구현부 =====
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