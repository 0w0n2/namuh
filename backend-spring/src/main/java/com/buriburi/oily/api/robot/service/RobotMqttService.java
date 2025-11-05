package com.buriburi.oily.api.robot.service;

import com.buriburi.oily.api.robot.entity.RobotStatus;
import com.fasterxml.jackson.databind.JsonNode;
import com.fasterxml.jackson.databind.ObjectMapper;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.integration.annotation.ServiceActivator;
import org.springframework.messaging.Message;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Map;

@Slf4j
@Service
@RequiredArgsConstructor
public class RobotMqttService {

    private final RobotSTOMPService robotSTOMPService;
    private final ObjectMapper objectMapper;

    private static final Map<String, RobotStatus> CMD_TO_STATUS = Map.of(
            "start", RobotStatus.WORKING,
            "hello", RobotStatus.HI,
            "make_heart", RobotStatus.HEART,
            "idle", RobotStatus.IDLE
    );

    /**
     * MQTT로부터 수신된 메시지를 처리
     */
    @Transactional
    @ServiceActivator(inputChannel = "mqttInputChannel")
    public void handleMessage(Message<?> message) {
        // String topic = (String) message.getHeaders().get(MqttHeaders.RECEIVED_TOPIC);
        String payloadStr = String.valueOf(message.getPayload());

        try {
            JsonNode json = objectMapper.readTree(payloadStr);   // ✅ 재사용
            String command = json.path("command").asText(null);

            RobotStatus status = mapCommandToStatus(command);

            // 상태 갱신 + STOMP 브로드캐스트
            robotSTOMPService.updateStatus(1L, String.valueOf(status));

        } catch (Exception e) {
            log.error("❌ Failed to process MQTT payload: {}", payloadStr, e);
        }
    }

    private RobotStatus mapCommandToStatus(String command) {
        if (command == null) return RobotStatus.UNKNOWN;
        return CMD_TO_STATUS.getOrDefault(command.toLowerCase(), RobotStatus.UNKNOWN);
    }
}
