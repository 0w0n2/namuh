package com.buriburi.oily.global.security.oauth;

import org.springframework.security.core.GrantedAuthority;
import org.springframework.security.core.authority.SimpleGrantedAuthority;
import org.springframework.security.oauth2.core.user.OAuth2User;

import java.util.Collection;
import java.util.List;
import java.util.Map;

public class OAuthUserPrincipal implements OAuth2User {

    private final Long memberId;
    private final String email;
    private final String role;
    private final Map<String, Object> attributes;

    public OAuthUserPrincipal(Long memberId, String email, String role, Map<String, Object> attributes) {
        this.memberId = memberId;
        this.email = email;
        this.role = role;
        this.attributes = attributes;
    }

    public Long getMemberId() { return memberId; }
    public String getEmail() { return email; }

    @Override public Map<String, Object> getAttributes() { return attributes; }
    @Override public Collection<? extends GrantedAuthority> getAuthorities() {
        return List.of(new SimpleGrantedAuthority(role));
    }
    @Override public String getName() { return String.valueOf(memberId); }
}
