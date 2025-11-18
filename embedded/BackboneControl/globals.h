#pragma once

// ===== 공용으로 사용되는 전역 변수 및 타입 정의 =====

// 비동기 액션(동작) 관리
enum ActionType {
  ACTION_NONE,
  ACTION_HELLO,
  ACTION_NOD,
  ACTION_SHAKE,
  ACTION_MAKE_HEART,
  ACTION_MAKE_HUG,
  ACTION_SCISSORS,
  ACTION_ROCK,
  ACTION_PAPER,
  ACTION_ATE_ALL,
  ACTION_SET_JOINT,
  ACTION_CALL_TORI
};

extern ActionType currentAction;
extern int actionStep;
extern unsigned long actionLastStepTime;

// set_joint 액션을 위한 전역 변수
extern int targetServoId;
extern int targetAngle;
extern int moveTimeMs;

#include <ESP32Servo.h>
extern Servo neckYawServo;
extern Servo neckPitchServo;
extern Servo waistYawServo;
