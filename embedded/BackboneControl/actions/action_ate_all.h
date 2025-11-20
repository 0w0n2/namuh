#pragma once

void handleAteAllAction() {
    static float startPitch;

    switch (actionStep) {
        case 0:
            Serial.println("[ACTION] Ate All (Smooth): Step 0");
            startPitch = servoAnims[1].currentAngle;
            moveTo(1, startPitch - 25, 500); // 만족스럽게 깊이
            actionStep = 1;
            break;
        case 1:
            if (!isMoving()) {
                Serial.println("[ACTION] Ate All (Smooth): Step 1 (Finish)");
                moveTo(1, startPitch, 500);
                actionStep = 2;
            }
            break;
        case 2:
            if (!isMoving()) {
                currentAction = ACTION_NONE;
                detachWaistServo();
            }
            break;
    }
}