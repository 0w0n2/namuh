package com.buriburi.oily.api.robot.dto.in;

import lombok.AllArgsConstructor;
import lombok.Getter;

@Getter
@AllArgsConstructor
public class RobotStatusMessage {
    private Long robotId;
    private String status;
    private Long  ts;        // epoch millis (optional)
}
