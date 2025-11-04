package com.buriburi.oily.api.session.service;

import com.buriburi.oily.api.session.dto.out.SessionResponseDto;
import com.buriburi.oily.api.session.dto.out.TokenResponseDto;
import com.buriburi.oily.global.exception.BaseException;
import com.buriburi.oily.global.properties.OpenViduProperties;
import com.buriburi.oily.global.response.BaseResponseStatus;
import io.openvidu.java.client.*;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.util.Map;

@Service
@RequiredArgsConstructor
public class ChannelServiceImpl implements ChannelService {

    private final OpenViduProperties openViduProperties;
    private final OpenVidu openVidu;

    /** 세션을 찾거나 생성한 후, 토큰을 발급 */
    public TokenResponseDto createConnection(String channelId, String participantId, String role) {
        final String customSessionId = generateCustomSessionId(channelId);

        try {
            openVidu.fetch();
            Session session = openVidu.getActiveSession(customSessionId);

            // 세션이 없으면 새로 생성
            if (session == null) {
                session = openVidu.createSession(SessionProperties
                        .fromJson(Map.of("customSessionId", customSessionId))
                        .build());
            }

            // 연결을 위한 serverData 생성
            String serverData = String.format("{\"participantId\":\"%s\"}", participantId);

            // OpenVidu role 설정 ("PUBLISHER", "SUBSCRIBER" 문자열을 Enum으로 변환)
            OpenViduRole openViduRole = OpenViduRole.valueOf(role.toLowerCase());

            // Connection 속성 설정
            ConnectionProperties props = ConnectionProperties
                    .fromJson(Map.of(
                            "data", serverData,
                            "role", openViduRole.name()
                    ))
                    .build();

            // 토큰 생성 및 반환
            Connection connection = session.createConnection(props);
            return new TokenResponseDto(connection.getToken());
        } catch (OpenViduJavaClientException | OpenViduHttpException e) {
            throw new BaseException(BaseResponseStatus.OPENVIDU_SERVER_ERROR);
        } catch (IllegalArgumentException e) {
            throw new BaseException(BaseResponseStatus.INVALID_INPUT_VALUES);
        }
    }

    /** 세션 정보 조회 */
    public SessionResponseDto getSessionInfo(String sessionId) {
    }

    /** OpenVidu 세션 ID 발급 */
    private String generateCustomSessionId(String channelId) {
        return openViduProperties.getSessionPrefix() + channelId;
    }
}
