package com.buriburi.oily.api.member.dto.in;

import io.swagger.v3.oas.annotations.media.Schema;

public record UpdateNicknameRequest(
        @Schema(description = "변경할 닉네임", example = "말랑한고양이1234")
        String nickname
){}
