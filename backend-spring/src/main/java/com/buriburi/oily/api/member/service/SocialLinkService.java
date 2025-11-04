package com.buriburi.oily.api.member.service;

import com.buriburi.oily.api.member.entity.Member;
import com.buriburi.oily.api.member.entity.MemberSocial;
import com.buriburi.oily.api.member.entity.Role;
import com.buriburi.oily.api.member.entity.SocialProvider;
import com.buriburi.oily.api.member.repository.MemberRepository;
import com.buriburi.oily.api.member.repository.MemberSocialRepository;
import com.buriburi.oily.global.security.oauth.user.OAuth2UserInfo;
import lombok.RequiredArgsConstructor;
import org.springframework.security.crypto.password.PasswordEncoder;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@RequiredArgsConstructor
public class SocialLinkService {

    private final MemberRepository memberRepository;
    private final MemberSocialRepository memberSocialRepository;
    private final PasswordEncoder passwordEncoder;

    /**
     * 1) (provider, providerId)로 기존 연동 존재 → 그 회원 리턴
     * 2) 없으면 email로 기존 회원 찾기 → 있으면 소셜 연동 신규 insert
     * 3) 둘 다 없으면 회원 생성 후 소셜 연동 insert
     */
    @Transactional
    public Member resolveOrCreateMember(OAuth2UserInfo info) {
        SocialProvider provider = info.getProvider();
        String providerId = info.getProviderId();
        String email = info.getEmail();

        if (providerId == null || providerId.isBlank()) {
            throw new IllegalArgumentException("소셜 providerId가 없습니다.");
        }

        // 1) provider + providerId 매핑 존재?
        MemberSocial linked = memberSocialRepository
                .findByProviderNameAndProviderId(provider, providerId)
                .orElse(null);
        if (linked != null) return linked.getMember();

        // 2) 이메일 기반 기존 회원?
        if (email != null && !email.isBlank()) {
            Member existing = memberRepository.findByEmail(email).orElse(null);
            if (existing != null) {
                // 소셜 연동 insert
                memberSocialRepository.save(MemberSocial.builder()
                        .member(existing)
                        .email(email)
                        .providerName(provider)
                        .providerId(providerId)
                        .build());
                return existing;
            }
        }

        // 3) 신규 회원 생성
        String nickname = makeNickname(info.getName());
        String randomPassword = passwordEncoder.encode("SOCIAL:" + provider + ":" + System.nanoTime());

        Member created = memberRepository.save(Member.builder()
                .email(email != null ? email : provider.name() + "_" + providerId + "@no-email.local")
                .password(randomPassword)
                .nickname(nickname)
                .role(Role.USER)
                .build());

        memberSocialRepository.save(MemberSocial.builder()
                .member(created)
                .email(created.getEmail()) // email이 null일 수 있어 위에서 대체 이메일 사용
                .providerName(provider)
                .providerId(providerId)
                .build());

        return created;
    }

    private String makeNickname(String raw) {
        String base = (raw == null || raw.isBlank()) ? "user" : raw.trim();
        if (base.length() > 10) base = base.substring(0, 10);

        // 간단 중복 회피
        String candidate = base;
        int seq = 1;
        while (memberRepository.existsByNickname(candidate)) {
            candidate = base + (seq++);
            if (candidate.length() > 10) { // 길이 제한 유지
                candidate = base.substring(0, Math.max(1, 10 - String.valueOf(seq).length())) + seq;
            }
        }
        return candidate;
    }
}
