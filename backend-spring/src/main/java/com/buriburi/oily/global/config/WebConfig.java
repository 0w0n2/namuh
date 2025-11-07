package com.buriburi.oily.global.config;

import com.buriburi.oily.global.properties.SecurityCorsProperties;
import lombok.RequiredArgsConstructor;
import org.springframework.boot.context.properties.EnableConfigurationProperties;
import org.springframework.context.annotation.Configuration;
import org.springframework.web.servlet.config.annotation.CorsRegistry;
import org.springframework.web.servlet.config.annotation.WebMvcConfigurer;

@Configuration
@RequiredArgsConstructor
@EnableConfigurationProperties(SecurityCorsProperties.class)
public class WebConfig implements WebMvcConfigurer {

    private final SecurityCorsProperties securityCorsProperties;

    @Override
    public void addCorsMappings(CorsRegistry registry) {
        registry.addMapping("/**")
                .allowedOrigins(securityCorsProperties.allowedOrigins().toArray(new String[0]))
                .allowedMethods(securityCorsProperties.allowedMethods().toArray(new String[0]))
                .exposedHeaders(securityCorsProperties.exposedHeaders().toArray(new String[0]))
                .allowCredentials(Boolean.TRUE.equals(securityCorsProperties.allowCredentials()))
                .allowCredentials(true);
    }
}
