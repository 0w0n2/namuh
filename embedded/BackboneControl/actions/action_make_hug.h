#pragma once

void handleMakeHugAction() {
    static float startPitch;

    switch (actionStep) {
        case 0: // 첫번째 끄덕임
            Serial.println("[ACTION] Hug (Smooth): Step 0");
            startPitch = servoAnims[1].currentAngle;
            moveTo(1, startPitch - 15, 150);
            moveTo(2, SERVO_WAIST_YAW_INIT, 300); // 허리 정렬 추가
            actionStep = 1;
            break;
        case 1:
            if (!isMoving()) {
                moveTo(1, startPitch, 150);
                actionStep = 2;
            }
            break;
        case 2:
            if (!isMoving()) {
                moveTo(1, startPitch - 15, 150);
                actionStep = 3;
            }
            break;
        case 3:
            if (!isMoving()) {
                moveTo(1, startPitch, 150);
                actionStep = 4;
            }
            break;
        case 4:
            if (!isMoving()) {
                moveTo(1, startPitch - 15, 150);
                actionStep = 5;
            }
            break;
        case 5:
            if (!isMoving()) {
                moveTo(1, startPitch, 150);
                actionStep = 6;
            }
            break;
        case 6:
            if (!isMoving()) {
                currentAction = ACTION_NONE;
                detachWaistServo();
            }
            break;
    }
}