package com.buriburi.oily.global.security.oauth.user;

import com.buriburi.oily.api.member.entity.SocialProvider;
import org.springframework.security.oauth2.core.user.OAuth2User;

import java.util.Map;

public class GoogleUserInfo implements OAuth2UserInfo {

    private final Map<String, Object> attributes;

    public GoogleUserInfo(OAuth2User oAuth2User) {
        this.attributes = oAuth2User.getAttributes();
    }

    @Override public SocialProvider getProvider() { return SocialProvider.GOOGLE; }
    @Override public String getProviderId() { return (String) attributes.get("sub"); }
    @Override public String getEmail() { return (String) attributes.get("email"); }
    @Override public String getName() { return (String) attributes.getOrDefault("name", "user"); }
    @Override public Map<String, Object> getAttributes() { return attributes; }
}
