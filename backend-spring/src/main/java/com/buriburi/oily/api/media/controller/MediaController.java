package com.buriburi.oily.api.media.controller;

import com.buriburi.oily.api.media.service.MediaService;
import com.buriburi.oily.global.response.BaseResponse;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@Tag(name = "Media", description = "범용 미디어 API")
@Validated
@RestController
@RequestMapping("/v1/media")
@RequiredArgsConstructor
public class MediaController {

    private final MediaService mediaService;

    /**
     * S3 연결 상태 확인
     */
    @Operation(summary = "S3 연결 헬스체크 테스트",
            description = "S3 버킷 접근이 가능한지 확인합니다.")
    @GetMapping("/health-check")
    public BaseResponse<Boolean> healthCheck() {
        return BaseResponse.onSuccess(mediaService.healthCheck());
    }
}
