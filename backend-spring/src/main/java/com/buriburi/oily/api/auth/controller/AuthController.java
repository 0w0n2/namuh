package com.buriburi.oily.api.auth.controller;

import com.buriburi.oily.api.auth.dto.request.TokenRefreshRequest;
import com.buriburi.oily.api.auth.dto.response.TokenResponse;
import com.buriburi.oily.global.security.jwt.JwtTokenProvider;
import com.buriburi.oily.global.security.jwt.RefreshTokenService;
import io.jsonwebtoken.Claims;
import io.jsonwebtoken.Jws;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.HttpHeaders;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

@RestController
@RequiredArgsConstructor
@RequestMapping("/v1/auth")
public class AuthController {

    @Value("${spring.security.oauth2.authorize-uri}")
    private String googleAuthorizeUri;

    private final JwtTokenProvider tokenProvider;
    private final RefreshTokenService refreshTokenService;

    @PostMapping("/redirect")
    public ResponseEntity<Void> redirectToGoogle() {
        return ResponseEntity.status(302)
                .header(HttpHeaders.LOCATION, googleAuthorizeUri)
                .build();
    }

    @PostMapping("/refresh")
    public ResponseEntity<TokenResponse> refresh(@RequestBody @Valid TokenRefreshRequest request) {
        Jws<io.jsonwebtoken.Claims> jws = tokenProvider.parse(request.refreshToken());
        Claims claims = jws.getBody();
        if (!"refresh".equals(claims.get("typ", String.class))) {
            return ResponseEntity.status(401).build();
        }
        Long memberId = Long.valueOf(claims.getSubject());

        // Redis 검증
        if (!refreshTokenService.matches(memberId, request.refreshToken())) {
            return ResponseEntity.status(401).build();
        }

        String email = claims.get("email", String.class); // refresh에는 email을 넣지 않았으므로 null 가능
        String access = tokenProvider.createAccessToken(memberId, email, "ROLE_USER");

        return ResponseEntity.ok(new TokenResponse(access));
    }

    @PostMapping("/logout")
    public ResponseEntity<Void> logout(@RequestHeader("X-USER-ID") Long memberId) {
        refreshTokenService.delete(memberId);
        return ResponseEntity.noContent().build();
    }
}
