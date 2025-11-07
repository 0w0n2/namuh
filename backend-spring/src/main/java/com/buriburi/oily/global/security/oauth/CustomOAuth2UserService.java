package com.buriburi.oily.global.security.oauth;

import com.buriburi.oily.api.member.entity.Member;
import com.buriburi.oily.api.member.entity.MemberSocial;
import com.buriburi.oily.api.member.entity.Role;
import com.buriburi.oily.api.member.entity.SocialProvider;
import com.buriburi.oily.api.member.repository.MemberRepository;
import com.buriburi.oily.api.member.repository.MemberSocialRepository;
import lombok.RequiredArgsConstructor;
import org.springframework.security.oauth2.client.userinfo.DefaultOAuth2UserService;
import org.springframework.security.oauth2.client.userinfo.OAuth2UserRequest;
import org.springframework.security.oauth2.core.user.OAuth2User;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Map;

@Service
@RequiredArgsConstructor
public class CustomOAuth2UserService extends DefaultOAuth2UserService {

    private final MemberRepository memberRepository;
    private final MemberSocialRepository memberSocialRepository;

    @Override
    @Transactional
    public OAuth2User loadUser(OAuth2UserRequest req) {
        OAuth2User user = super.loadUser(req);

        String registrationId = req.getClientRegistration().getRegistrationId(); // google
        Map<String, Object> attrs = user.getAttributes();

        // Google 표준 값
        String email = (String) attrs.get("email");
        String sub = (String) attrs.get("sub");
        String name = (String) attrs.getOrDefault("name", "user");

        SocialProvider provider = SocialProvider.GOOGLE;

        MemberSocial social = memberSocialRepository
                .findByProviderNameAndProviderId(provider, sub)
                .orElseGet(() -> {
                    // Member 생성(최초 가입)
                    Member member = memberRepository.findByEmail(email)
                            .orElseGet(() -> memberRepository.save(
                                    Member.builder()
                                            .email(email)
                                            .nickname(generateNickname(name))
                                            .role(Role.USER)
                                            .build()
                            ));
                    MemberSocial ms = new MemberSocial();
                    ms.setMember(member);
                    ms.setEmail(email);
                    ms.setProviderName(provider);
                    ms.setProviderId(sub);
                    return memberSocialRepository.save(ms);
                });

        return new OAuthUserPrincipal(social.getMember().getId(), email, "ROLE_USER", attrs);
    }

    private String generateNickname(String base) {
        String seed = base.replaceAll("\\s+", "");
        String nick = seed;
        int i = 1;
        while (memberRepository.existsByNickname(nick)) {
            nick = seed + i++;
        }
        return nick;
    }
}
