package com.buriburi.oily.api.robot.dto;

import lombok.AllArgsConstructor;
import lombok.Getter;

@Getter
@AllArgsConstructor
public class RobotStatusMessage {
    private Long robotId;
    private String status;
    private long  ts;        // epoch millis (optional)
}
