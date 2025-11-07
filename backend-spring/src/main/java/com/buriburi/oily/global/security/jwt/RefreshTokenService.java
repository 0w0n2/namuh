package com.buriburi.oily.global.security.jwt;

import com.buriburi.oily.global.util.RedisUtils;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;

import java.time.Duration;

@Service
@RequiredArgsConstructor
public class RefreshTokenService {

    private static final String PREFIX = "RT:"; // RT:{memberId}

    private final RedisUtils redis;

    private String key(Long memberId) {
        return PREFIX + memberId;
    }

    public void save(Long memberId, String refreshToken, long expiresSeconds) {
        redis.setValue(key(memberId), refreshToken, Duration.ofSeconds(expiresSeconds));
    }

    public String get(Long memberId) {
        return redis.getValue(key(memberId), String.class).orElse(null);
    }

    public boolean matches(Long memberId, String refreshToken) {
        String saved = get(memberId);
        return saved != null && saved.equals(refreshToken);
    }

    public void delete(Long memberId) {
        redis.deleteValue(key(memberId));
    }

    public boolean exists(Long memberId) {
        return redis.keyExists(key(memberId));
    }
}
