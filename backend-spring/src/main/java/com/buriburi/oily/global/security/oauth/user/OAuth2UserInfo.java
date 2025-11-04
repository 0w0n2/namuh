package com.buriburi.oily.global.security.oauth.user;

import com.buriburi.oily.api.member.entity.SocialProvider;

import java.util.Map;

public interface OAuth2UserInfo {
    SocialProvider getProvider();
    String getProviderId(); // sub(google), id(kakao/naver 변환 시)
    String getEmail();
    String getName();
    Map<String, Object> getAttributes();
}
