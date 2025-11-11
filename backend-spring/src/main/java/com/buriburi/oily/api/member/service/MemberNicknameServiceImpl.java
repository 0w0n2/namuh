package com.buriburi.oily.api.member.service;

import com.buriburi.oily.api.member.dto.in.UpdateNicknameRequest;
import com.buriburi.oily.api.member.entity.Member;
import com.buriburi.oily.api.member.repository.MemberRepository;
import com.buriburi.oily.global.exception.BaseException;
import com.buriburi.oily.global.response.BaseResponseStatus;
import com.buriburi.oily.global.security.provider.TokenProvider;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.http.HttpHeaders;
import org.springframework.transaction.annotation.Transactional;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import static com.buriburi.oily.global.constant.SecurityConstants.GRANT_TYPE;

@Service
@RequiredArgsConstructor
@Transactional
public class MemberNicknameServiceImpl implements MemberService{

    private final TokenProvider tokenProvider;
    private final MemberRepository memberRepository;

    @Override
    public void updateNickname(HttpServletRequest request, UpdateNicknameRequest requestDto) {
        if (requestDto == null || !StringUtils.hasText(requestDto.nickname())) {
            throw new BaseException(BaseResponseStatus.INVALID_INPUT_VALUES);
        }

        String newNickname = requestDto.nickname().trim();

        // 중복 닉네임 체크
        if (memberRepository.existsByNickname(newNickname)) {
            throw new BaseException(BaseResponseStatus.DUPLICATE_NICKNAME);
        }

        // memberUuid 추출
        String accessToken = extractAccessToken(request);
        String memberUuid = tokenProvider.getSubjectFromToken(accessToken);
        if (!StringUtils.hasText(memberUuid)) {
            throw new BaseException(BaseResponseStatus.INVALID_JWT_TOKEN);
        }

        // 회원 조회
        Member member = memberRepository.findByUuid(memberUuid)
                .orElseThrow(() -> new BaseException(BaseResponseStatus.NOT_FOUND));

        // 닉네임 변경
        member.updateNickname(newNickname);
    }

    private String extractAccessToken(HttpServletRequest request) {
        String header = request.getHeader(HttpHeaders.AUTHORIZATION);

        if (!StringUtils.hasText(header) || !header.startsWith(GRANT_TYPE)) {
            throw new BaseException(BaseResponseStatus.EXPIRED_JWT_TOKEN);
        }

        String token = header.substring(GRANT_TYPE.length());

        if (!tokenProvider.validateToken(token)) {
            throw new BaseException(BaseResponseStatus.INVALID_JWT_TOKEN);
        }

        return token;
    }
}
