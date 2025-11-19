#pragma once
#include "globals.h" // 전역 변수와 ActionType enum을 가져옴

// 'servo_actions.h'의 전체를 포함하는 대신, 필요한 함수만 "전방 선언"합니다.
// 이렇게 하면 순환 참조 문제가 해결됩니다.
void moveInitPose();

// 2. 명령어의 처리 방식을 구분하기 위한 enum을 새로 만듭니다.
enum CommandHandlerType {
  HANDLER_NONE,         // 아무것도 안함
  HANDLER_ACTION,       // 여러 단계로 구성된 동작 (기존 방식)
  HANDLER_IMMEDIATE_FN  // 특정 함수를 즉시 호출
};

extern ActionType currentAction;
extern int actionStep;
extern unsigned long actionLastStepTime;
extern bool isIdle;
extern unsigned long lastCommandTime;

// 즉시 호출될 함수를 가리키기 위한 함수 포인터
using ImmediateActionFn = void (*)();

struct CommandMapping {
  const char* commandString;
  CommandHandlerType handlerType;
  union { // union: 두 변수 중 하나만 저장하여 메모리를 아낌
    ActionType action;          // HANDLER_ACTION일 때 사용
    ImmediateActionFn function; // HANDLER_IMMEDIATE_FN일 때 사용
  };
};

// 5. 모든 명령어를 담은 "매핑 테이블"을 만듭니다.
static const CommandMapping commandMappings[] = {
  // --- 즉시 함수를 호출하는 명령어들 ---
  { "init_pose",    HANDLER_IMMEDIATE_FN, { .function = moveInitPose } },
//   { "good_night",   HANDLER_IMMEDIATE_FN, { .function = []{ neckPitchServo.write(120); } } }, // 간단한 동작은 람다로 즉시 정의

  // --- 여러 단계의 동작(Action)을 실행하는 명령어들 ---
  { "set_joint",    HANDLER_ACTION,     { .action = ACTION_SET_JOINT } }, // set_joint를 ACTION으로 변경
  { "good_night",   HANDLER_ACTION,     { .action = ACTION_HELLO } },
  { "hello",        HANDLER_ACTION,     { .action = ACTION_HELLO } },
  { "make_hello",   HANDLER_ACTION,     { .action = ACTION_HELLO } },
  { "good_morning", HANDLER_ACTION,     { .action = ACTION_NOD } },
  { "hungry",       HANDLER_ACTION,     { .action = ACTION_SHAKE } },
  { "make_heart",   HANDLER_ACTION,     { .action = ACTION_MAKE_HEART } },
  { "make_hug",     HANDLER_ACTION,     { .action = ACTION_MAKE_HUG } },
  { "scissors",     HANDLER_ACTION,     { .action = ACTION_SCISSORS } },
  { "rock",         HANDLER_ACTION,     { .action = ACTION_ROCK } },
  { "paper",        HANDLER_ACTION,     { .action = ACTION_PAPER } },
  { "ate_all",      HANDLER_ACTION,     { .action = ACTION_ATE_ALL } },
  { "call_tori",   HANDLER_ACTION,      { .action = ACTION_CALL_TORI } }, 
};

// 명령어 문자열을 받아 테이블에서 맞는 동작을 찾아 실행하는 함수
void executeCommand(const char* cmd, const JsonDocument& doc) { // doc을 인자로 받도록 수정
  for (const auto& mapping : commandMappings) {
    if (strcmp(cmd, mapping.commandString) == 0) {
      if (mapping.handlerType == HANDLER_ACTION) {
        // set_joint 액션일 경우, 파라미터를 전역 변수에 저장
        if (mapping.action == ACTION_SET_JOINT) {
          targetServoId = doc["id"];
          targetAngle = doc["angle"];
          moveTimeMs = doc["time_ms"] | 200; // 기본값 200ms
        }
        currentAction = mapping.action; // 복잡한 동작은 currentAction에 등록
      } else if (mapping.handlerType == HANDLER_IMMEDIATE_FN) {
        mapping.function();             // 간단한 동작은 함수 즉시 호출
      }
      return; // 명령어 처리 완료
    }
  }
  Serial.printf("Unknown command: %s\n", cmd);
}