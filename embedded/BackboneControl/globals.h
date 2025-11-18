#pragma once

// ===== 공용으로 사용될 모든 전역 변수와 타입을 여기에 정의합니다 =====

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
  ACTION_ATE_ALL
};

// extern 키워드: "이 변수들은 다른 파일(.ino)에 실제 정의되어 있으니, 여기서는 선언만 하고 가져다 쓰겠다"는 의미입니다.
extern ActionType currentAction;
extern int actionStep;
extern unsigned long actionLastStepTime;

// 서보모터 객체도 다른 파일에서 접근해야 하므로 extern으로 선언합니다.
#include <ESP32Servo.h>
extern Servo neckYawServo;
extern Servo neckPitchServo;
extern Servo waistYawServo;
