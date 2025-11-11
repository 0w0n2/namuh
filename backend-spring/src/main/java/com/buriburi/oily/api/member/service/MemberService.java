package com.buriburi.oily.api.member.service;

import com.buriburi.oily.api.member.dto.in.UpdateNicknameRequest;
import jakarta.servlet.http.HttpServletRequest;

public interface MemberService {
    void updateNickname(HttpServletRequest request, UpdateNicknameRequest requestDto);
}
