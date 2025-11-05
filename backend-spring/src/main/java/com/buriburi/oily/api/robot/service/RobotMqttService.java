package com.buriburi.oily.api.robot.service;

import com.buriburi.oily.api.robot.entity.RobotStatus;
import com.buriburi.oily.api.robot.repository.RobotRepository;
import com.fasterxml.jackson.databind.ObjectMapper;
import lombok.extern.slf4j.Slf4j;
import org.springframework.integration.annotation.ServiceActivator;
import org.springframework.integration.mqtt.support.MqttHeaders;
import org.springframework.messaging.Message;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Slf4j
@Service
public class RobotMqttService {

    private final RobotRepository robotRepository;
    private final RobotSTOMPService robotSTOMPService;

    public RobotMqttService(RobotRepository robotRepository, RobotSTOMPService robotSTOMPService) {
        this.robotRepository = robotRepository;
        this.robotSTOMPService = robotSTOMPService;
    }

    /**
     * MQTT로부터 수신된 메시지를 처리
     */
    @Transactional
    @ServiceActivator(inputChannel = "mqttInputChannel")
    public void handleMessage(Message<?> message) {
<<<<<<< HEAD
//        String topic = (String) message.getHeaders().get(MqttHeaders.RECEIVED_TOPIC); // topic 확인용
        String payloadStr = String.valueOf(message.getPayload());

        try {
            // JSON 파싱
=======
        String topic = (String) message.getHeaders().get(MqttHeaders.RECEIVED_TOPIC);
        String payloadStr = String.valueOf(message.getPayload());

        log.info("✅ MQTT Received - topic: {}", topic);
        log.info("📦 Payload: {}", payloadStr);

        try {
            // 1) JSON 파싱
>>>>>>> 93c4753 ([BE] feat: mqtt수신 후 status갱신)
            com.fasterxml.jackson.databind.ObjectMapper om = new com.fasterxml.jackson.databind.ObjectMapper();
            com.fasterxml.jackson.databind.JsonNode json = om.readTree(payloadStr);

            String command = json.path("command").asText(null);

            RobotStatus status = mapCommandToStatus(command);

            // 상태 갱신 + STOMP 브로드캐스트
            robotSTOMPService.updateStatus(1L, String.valueOf(status));

        } catch (Exception e) {
            log.error("❌ Failed to process MQTT payload", e);
        }
    }

    // command → RobotStatus 매핑
    private RobotStatus mapCommandToStatus(String command) {
        if (command == null) return RobotStatus.UNKNOWN;
        switch (command.toLowerCase()) {
            case "start":
                return RobotStatus.WORKING;
            case "hello":
                return RobotStatus.HI;
<<<<<<< HEAD
            case "make_heart":
                return RobotStatus.HEART;
            case "idle":
                return RobotStatus.IDLE;
=======
            case "idle":
                return RobotStatus.IDLE;
            case "fail":
                return RobotStatus.ERROR;
>>>>>>> 93c4753 ([BE] feat: mqtt수신 후 status갱신)
            default:
                return RobotStatus.UNKNOWN;
        }
    }
}
