package com.buriburi.oily.global.security.oauth;

import com.buriburi.oily.api.member.entity.Member;
import com.buriburi.oily.api.member.service.SocialLinkService;
import com.buriburi.oily.global.security.oauth.user.GoogleUserInfo;
import com.buriburi.oily.global.security.oauth.user.OAuth2UserInfo;
import lombok.RequiredArgsConstructor;
import org.springframework.security.core.authority.SimpleGrantedAuthority;
import org.springframework.security.crypto.password.PasswordEncoder;
import org.springframework.security.oauth2.client.userinfo.DefaultOAuth2UserService;
import org.springframework.security.oauth2.client.userinfo.OAuth2UserRequest;
import org.springframework.security.oauth2.core.user.DefaultOAuth2User;
import org.springframework.security.oauth2.core.user.OAuth2User;
import org.springframework.stereotype.Service;

import java.util.Set;

@Service
@RequiredArgsConstructor
public class CustomOAuth2UserService extends DefaultOAuth2UserService {

    private final SocialLinkService socialLinkService;
    private final PasswordEncoder passwordEncoder; // 필요 시 사용

    @Override
    public OAuth2User loadUser(OAuth2UserRequest userRequest) {
        OAuth2User oAuth2User = super.loadUser(userRequest);

        String registrationId = userRequest.getClientRegistration().getRegistrationId(); // google, naver, kakao ...

        OAuth2UserInfo info = switch (registrationId.toLowerCase()) {
            case "google" -> new GoogleUserInfo(oAuth2User);
            default -> throw new IllegalArgumentException("지원하지 않는 소셜 로그인 제공자: " + registrationId);
        };

        // 핵심: 소셜 ↔ 회원 매핑 처리
        Member member = socialLinkService.resolveOrCreateMember(info);

        return new DefaultOAuth2User(
                Set.of(new SimpleGrantedAuthority("ROLE_" + member.getRole().name())),
                oAuth2User.getAttributes(),
                "email"  // principal name attribute key
        );
    }
}
