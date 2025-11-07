package com.buriburi.oily.global.properties;

import org.springframework.boot.context.properties.ConfigurationProperties;

import java.util.List;

@ConfigurationProperties(prefix = "security.oauth2.cors")
public record SecurityProperties(
        List<String> allowedOrigins,
        List<String> allowedMethods,
        List<String> allowedHeaders,
        Boolean allowCredentials,
        List<String> exposedHeaders,
        Long maxAge
) {
}
