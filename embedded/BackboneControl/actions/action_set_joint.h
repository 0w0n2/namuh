#pragma once

void handleSetJointAction() {
    // servo_id, angle, time_ms는 mqtt_helpers.h에서 전역 변수로 설정됨
    if (actionStep == 0) {
        Serial.printf("[ACTION] Set Joint (Smooth): servo_id=%d to angle=%d in %dms\n", targetServoId, targetAngle, moveTimeMs);
        moveTo(targetServoId, targetAngle, moveTimeMs);
        actionStep = 1;
    }

    if (actionStep == 1) {
        if (!isMoving()) {
            Serial.println("[ACTION] Set Joint (Smooth): Finished");
            currentAction = ACTION_NONE;
            detachWaistServo();
        }
    }
}