package com.buriburi.oily.api.debug;

import lombok.RequiredArgsConstructor;
import org.springframework.data.redis.core.RedisTemplate;
import org.springframework.data.redis.core.StringRedisTemplate;
import org.springframework.web.bind.annotation.*;

import java.time.Duration;
import java.util.Map;

@RestController
@RequestMapping("/debug/redis")
@RequiredArgsConstructor
public class RedisDebugController {

    private final StringRedisTemplate srt;
    private final RedisTemplate<String, Object> rt;

    @GetMapping("/ping")
    public String ping() {
        return srt.getRequiredConnectionFactory().getConnection().ping();
    }

    @PostMapping("/kv")
    public Map<String, String> set(@RequestParam String key, @RequestParam String value) {
        srt.opsForValue().set(key, value, Duration.ofMinutes(5)); // TTL 5분
        return Map.of("key", key, "value", srt.opsForValue().get(key));
    }

    @GetMapping("/kv")
    public Map<String, String> get(@RequestParam String key) {
        return Map.of("key", key, "value", srt.opsForValue().get(key));
    }

    @PostMapping("/zadd")
    public String zadd(@RequestParam String key, @RequestParam String member, @RequestParam double score) {
        srt.opsForZSet().add(key, member, score);
        return "OK";
    }
}
