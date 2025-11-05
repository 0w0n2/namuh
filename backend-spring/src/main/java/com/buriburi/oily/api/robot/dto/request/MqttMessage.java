package com.buriburi.oily.api.robot.dto.request;

import com.fasterxml.jackson.annotation.JsonProperty;
import lombok.Data;

import java.util.List;

@Data
public class MqttMessage {

    private String type;
    private String command;
    private List<Integer> angles;

    @JsonProperty("time_ms")
    private Integer timeMs;

    private String who;

    @JsonProperty("who_hop")
    private String whoHop;
}
