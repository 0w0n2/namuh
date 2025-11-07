package com.buriburi.oily.global.response;

import lombok.AllArgsConstructor;
import lombok.Getter;
import org.springframework.http.HttpStatus;
import org.springframework.http.HttpStatusCode;

@Getter
@AllArgsConstructor
public enum BaseResponseStatus {

    /**
     * 2XX: Success(요청 성공)
     */
    SUCCESS(HttpStatus.OK, true, 200, "요청에 성공하였습니다."),

    /**
     * 4XX: Client Error(사용자 요청 에러)
     */
    INVALID_PARAMETER(HttpStatus.BAD_REQUEST, false, 400, "잘못된 요청입니다."),
    PAYLOAD_TOO_LARGE(HttpStatus.PAYLOAD_TOO_LARGE, false, 413, "파일 업로드 용량 초과입니다. (파일 당 요청합계 제한을 확인하세요.)"),
    NOT_FOUND(HttpStatus.NOT_FOUND, false, 404, "요청하신 정보를 찾을 수 없습니다."),

    /**
     * 5XX: Server Error(서버 에러)
     */
    INTERNAL_SERVER_ERROR(HttpStatus.CONFLICT, false, 500, "서버에서 예기치 않은 오류가 발생했습니다."),
    OPENVIDU_SERVER_ERROR(HttpStatus.INTERNAL_SERVER_ERROR, false, 500, "OpenVidu 서버에서 예기치 않은 오류가 발생했습니다."),
    DATABASE_CONSTRAINT_VIOLATION(HttpStatus.CONFLICT, false, 509, "데이터베이스 제약 조건을 위반했습니다."
            + "(유니크 키 중복, 외래 키 위반, NOT NULL 위반 등에서 발생합니다.)"),

    /**
     * General Exceptions
     * -1500
     */
    INVALID_INPUT_VALUES(HttpStatus.BAD_REQUEST, false, -1502, "입력 데이터가 올바르지 않습니다."),

    /**
     * OpenVidu(WebRTC) Exceptions
     * -1600
     */
    OPENVIDU_TOKEN_NOT_FOUND(HttpStatus.BAD_REQUEST, false, -1600, "세션 접근 권한이 없습니다."),
    OPENVIDU_SESSION_NOT_FOUND(HttpStatus.NOT_FOUND, false, -1604, "존재하지 않는 세션입니다."),

    /**
     * AWS 에러
     * -1700
     */
    S3_FILE_UPLOAD_FAILED(HttpStatus.INTERNAL_SERVER_ERROR, false, -1700, "파일 업로드에 실패했습니다.");

    private final HttpStatusCode httpStatusCode;
    private final boolean isSuccess;
    private final int code;
    private final String message;
}
