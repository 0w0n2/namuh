package com.buriburi.oily.api.robot.service;

import com.buriburi.oily.api.robot.dto.request.RobotStatusMessage;
import com.buriburi.oily.api.robot.entity.Robot;
import com.buriburi.oily.api.robot.entity.RobotStatus;
import com.buriburi.oily.api.robot.repository.RobotRepository;
import com.buriburi.oily.global.exception.BaseException;
import com.buriburi.oily.global.response.BaseResponseStatus;
import lombok.RequiredArgsConstructor;
import org.springframework.messaging.simp.SimpMessagingTemplate;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;

@Service
@RequiredArgsConstructor
public class RobotSTOMPService {

    private final RobotRepository robotRepository;
    private final SimpMessagingTemplate messagingTemplate;

    private static String topicOf(Long robotId) {
        return "/sub/robot/" + robotId;
    }

    @Transactional
    public RobotStatus updateStatus(Long robotId, String newStatusRaw) {
        Robot robot = robotRepository.findById(robotId)
                .orElseThrow(() -> new BaseException(BaseResponseStatus.NOT_FOUND));

        // 입력 문자열 -> enum 변환
        RobotStatus newStatus = parseStatus(newStatusRaw);

        robot.updateStatus(newStatus);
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

    /**
     * status 문자열 변환
     */
    private RobotStatus parseStatus(String raw) {
        if (!StringUtils.hasText(raw)) {
            throw new BaseException(BaseResponseStatus.INVALID_INPUT_VALUES);
        }
        try {
            return RobotStatus.valueOf(raw.trim().toUpperCase());
        } catch (IllegalArgumentException ex) {
            throw new BaseException(BaseResponseStatus.INVALID_INPUT_VALUES);
        }
    }
}
