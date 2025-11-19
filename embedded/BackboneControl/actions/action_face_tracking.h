#pragma once

void handleTrackingAction() {
  // 서보 업데이트 주기 제어를 위한 static 변수
  static unsigned long lastTrackingUpdateTime = 0;
  const unsigned int trackingUpdateInterval = 20; // 20ms마다 (초당 50회) 업데이트

  unsigned long now = millis();
  if (now - lastTrackingUpdateTime > trackingUpdateInterval) {
    lastTrackingUpdateTime = now;

    // 현재 서보 각도 읽기
    int currentYaw = neckYawServo.read();
    int currentPitch = neckPitchServo.read();
    
    // 오차 계산 (화면 중앙 0.5와 목표점의 차이)
    float errorX = trackingTargetX - 0.5;
    float errorY = trackingTargetY - 0.5;

    // 데드존(Deadzone) 설정 
    // 오차가 너무 작으면 떨림 방지를 위해 움직이지 않음
    float deadzone = 0.05; 

    // 이동 속도 (Gain) - 한 번 루프에 움직일 각도
    int speedGain = 2; 

    // ----- Yaw (좌우) 제어 -----
    int nextYaw = currentYaw;
    if (abs(errorX) > deadzone) {
      // 로봇의 서보 방향에 따라 부호를 수정해야 할 수도 있음 (+/-)
      // 예: 화면 오른쪽에 사람(X > 0.5) -> 로봇도 오른쪽을 봐야 함
      if (errorX > 0) { 
         nextYaw -= speedGain; 
      } else {          
         nextYaw += speedGain;
      }
    }

    // ----- Pitch (상하) 제어 -----
    int nextPitch = currentPitch;
    if (abs(errorY) > deadzone) {
      // 화면 아래쪽에 사람(Y > 0.5) -> 고개를 숙이기
      if (errorY > 0) { 
         nextPitch += speedGain; 
      } else {          
         nextPitch -= speedGain;
      }
    }

    // 각도 제한 (하드웨어 보호)
    nextYaw = constrain(nextYaw, 0, 180);
    // nextPitch = constrain(nextPitch, 45, 135); // 안전 함수로 대체됨

    // 로그 추가: 어떤 종류의 움직임인지, 목표 좌표와 계산된 각도를 출력
    Serial.printf("[TRACKING] Target(%.2f, %.2f) -> Yaw: %d, Pitch: %d\n", trackingTargetX, trackingTargetY, nextYaw, nextPitch);

    // 서보 이동
    neckYawServo.write(nextYaw);
    safeWriteNeckPitch(nextPitch);
  }
}