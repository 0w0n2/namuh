// RobotWsController.java (기존 RobotController 대체 권장)
package com.buriburi.oily.api.robot.controller;

import com.buriburi.oily.api.robot.dto.request.RobotStatusRequest;
import com.buriburi.oily.api.robot.dto.request.RobotStatusMessage;
import com.buriburi.oily.api.robot.entity.RobotStatus;
import com.buriburi.oily.api.robot.service.RobotSTOMPService;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springframework.messaging.handler.annotation.DestinationVariable;
import org.springframework.messaging.handler.annotation.MessageMapping;
import org.springframework.messaging.simp.annotation.SubscribeMapping;
import org.springframework.stereotype.Controller;

@Controller
@RequiredArgsConstructor
@Slf4j
public class RobotSTOMPController {

    private final RobotSTOMPService robotWsService;

    // 1) 최초 구독 시 스냅샷 1회 응답
    //    클라이언트는 "/pub/robot/{id}" 로 SUBSCRIBE → 1회성 메시지 수신
    @SubscribeMapping("/robot/{id}")
    public RobotStatusMessage snapshot(@DestinationVariable Long id) {
        RobotStatus current = robotWsService.currentStatus(id);
        return new RobotStatusMessage(id, current.name(), System.currentTimeMillis());
    }

    // 2) 상태 변경 (publish)
    //    클라이언트는 "/pub/robot/{id}/status" 로 SEND
    //    서비스에서 DB 업데이트 후 "/sub/robot/{id}" 로 브로드캐스트
    @MessageMapping("/robot/{id}/status")
    public void changeStatus(@DestinationVariable Long id, RobotStatusRequest req) {
//        log.info("robotId: {}, newStatus: {}", id, req.getStatus());
        robotWsService.updateStatus(id, req.getStatus());
    }
}
