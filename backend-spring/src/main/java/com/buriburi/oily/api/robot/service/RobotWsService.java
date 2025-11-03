package com.buriburi.oily.api.robot.service;

import com.buriburi.oily.api.robot.dto.RobotStatusMessage;
import com.buriburi.oily.api.robot.entity.Robot;
import com.buriburi.oily.api.robot.entity.RobotStatus;
import com.buriburi.oily.api.robot.repository.RobotRepository;
import com.buriburi.oily.global.exception.BaseException;
import com.buriburi.oily.global.response.BaseResponseStatus;
import lombok.RequiredArgsConstructor;
import org.springframework.messaging.simp.SimpMessagingTemplate;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@RequiredArgsConstructor
public class RobotWsService {

    private final RobotRepository robotRepository;
    private final SimpMessagingTemplate messagingTemplate;

    private static String topicOf(Long robotId) {
        return "/sub/robot/" + robotId;
    }

    @Transactional
    public RobotStatus updateStatus(Long robotId, String newStatusRaw) {
        Robot robot = robotRepository.findById(robotId)
                .orElseThrow(() -> new BaseException(BaseResponseStatus.NOT_FOUND));

        RobotStatus newStatus = RobotStatus.valueOf(newStatusRaw.trim().toUpperCase());
        robot.updateStatus(newStatus);

        try {
            newStatus = RobotStatus.valueOf(newStatusRaw.trim().toUpperCase());
        } catch (IllegalArgumentException e) {
            throw new BaseException(BaseResponseStatus.INTERNAL_SERVER_ERROR);
        }

        // 실시간 전송
        RobotStatusMessage payload = new RobotStatusMessage(
                robotId, newStatus.name(), System.currentTimeMillis());
        messagingTemplate.convertAndSend(topicOf(robotId), payload);

        return newStatus;
    }

    @Transactional(readOnly = true)
    public RobotStatus currentStatus(Long robotId) {
        Robot robot = robotRepository.findById(robotId)
                .orElseThrow(() -> new BaseException(BaseResponseStatus.NOT_FOUND));
        return robot.getStatus();
    }
}
