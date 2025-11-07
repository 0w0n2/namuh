package com.buriburi.oily.global.security.oauth;

import com.buriburi.oily.global.security.jwt.JwtTokenProvider;
import com.buriburi.oily.global.security.jwt.RefreshTokenService;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.servlet.http.HttpServletResponse;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.security.core.Authentication;
import org.springframework.security.web.authentication.AuthenticationSuccessHandler;
import org.springframework.stereotype.Component;
import org.springframework.web.util.UriComponentsBuilder;
import org.springframework.http.HttpHeaders;
import org.springframework.http.ResponseCookie;

import java.io.IOException;

@Component
@RequiredArgsConstructor
public class OAuth2LoginSuccessHandler implements AuthenticationSuccessHandler {

    private final JwtTokenProvider tokenProvider;
    private final RefreshTokenService refreshTokenService;

    @Value("${spring.security.oauth2.client-redirect-uri}")
    private String clientRedirectUri;

    @Value("${jwt.refresh-exp-seconds}")
    private long refreshExpSeconds;

    @Value("${app.cookie.secure:false}")
    private boolean cookieSecure;

    private static final String REFRESH_COOKIE = "refresh_token";

    @Override
    public void onAuthenticationSuccess(HttpServletRequest request, HttpServletResponse response, Authentication auth)
            throws IOException {

        OAuthUserPrincipal p = (OAuthUserPrincipal) auth.getPrincipal();

        String accessToken  = tokenProvider.createAccessToken(p.getMemberId(), p.getEmail(), "ROLE_USER");
        String refreshToken = tokenProvider.createRefreshToken(p.getMemberId());

        // Redis 저장 (RT:{memberId})
        refreshTokenService.save(p.getMemberId(), refreshToken, refreshExpSeconds);

        // HttpOnly 쿠키로 refresh 전달
        ResponseCookie cookie = ResponseCookie.from(REFRESH_COOKIE, refreshToken)
                .httpOnly(true)
                .secure(cookieSecure)                         // https면 true
                .path("/")                                    // 필요시 "/v1/auth"로 좁혀도 됨
                .maxAge(refreshExpSeconds)
                .sameSite(cookieSecure ? "None" : "Lax")      // cross-site면 None+Secure 필수
                .build();
        response.addHeader(HttpHeaders.SET_COOKIE, cookie.toString());

        // 프론트에는 access만 전달
        String redirect = UriComponentsBuilder.fromUriString(clientRedirectUri)
                .queryParam("accessToken", accessToken)
                .build(true)
                .toUriString();

        response.sendRedirect(redirect);
    }
}