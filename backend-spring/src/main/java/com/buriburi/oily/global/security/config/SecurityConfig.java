package com.buriburi.oily.global.security.config;

import com.buriburi.oily.global.properties.SecurityCorsProperties;
import com.buriburi.oily.global.properties.SecurityOAuth2Properties;
import lombok.RequiredArgsConstructor;
import org.springframework.boot.autoconfigure.security.servlet.PathRequest;
import org.springframework.boot.context.properties.EnableConfigurationProperties;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.security.config.annotation.method.configuration.EnableMethodSecurity;
import org.springframework.security.config.annotation.web.builders.HttpSecurity;
import org.springframework.security.config.annotation.web.configuration.EnableWebSecurity;
import org.springframework.security.config.annotation.web.configuration.WebSecurityCustomizer;
import org.springframework.security.config.annotation.web.configurers.AbstractHttpConfigurer;
import org.springframework.security.crypto.bcrypt.BCryptPasswordEncoder;
import org.springframework.security.web.SecurityFilterChain;
import org.springframework.web.cors.CorsConfiguration;
import org.springframework.web.cors.CorsConfigurationSource;
import org.springframework.web.cors.UrlBasedCorsConfigurationSource;

/**
 * Spring Security 인증/인가 환경 설정 담당 클래스
 */
@Configuration
@EnableWebSecurity
@EnableMethodSecurity
@EnableConfigurationProperties({ SecurityCorsProperties.class, SecurityOAuth2Properties.class })
@RequiredArgsConstructor
public class SecurityConfig {

    /* properties */
    private final SecurityCorsProperties corsProperties;
    private final SecurityOAuth2Properties oAuth2Properties;

    @Bean
    public SecurityFilterChain securityFilterChain(HttpSecurity http) throws Exception {
        return http
                /* 기본 보안 설정 */
                .cors(cors -> cors.configurationSource(corsConfigurationSource())) // 커스텀 CORS 설정 적용
                .csrf(AbstractHttpConfigurer::disable) // CSRF 보호 비활성화
                .formLogin(AbstractHttpConfigurer::disable) // 폼 로그인 비활성화
                .httpBasic(AbstractHttpConfigurer::disable) // HTTP Basic 인증 비활성화
                // OAuth2 로그인은 인가 코드 교환 과정에 세션을 활용하므로 기본 세션 전략(IF_REQUIRED)을 사용
                //.sessionManagement(session -> session.sessionCreationPolicy(SessionCreationPolicy.IF_REQUIRED))

                /* 경로별 인가 규칙 설정 */
                .authorizeHttpRequests(auth -> auth
                        // OAuth2 로그인 관련 엔드포인트 허용
                        .requestMatchers(
                                "/",                         // 홈(필요 시)
                                "/login", "/logout",
                                "/oauth2/**",               // /oauth2/authorization/**
                                "/login/oauth2/**",         // /login/oauth2/code/**
                                "/error"                    // 에러 페이지
                        ).permitAll()
                        .anyRequest().authenticated()
                )

                /* OAuth2 Login 설정 - Google */
                .oauth2Login(oauth -> oauth
                        // /oauth2/authorization/google 로 시작(스프링 기본값)
                        .authorizationEndpoint(authorization -> authorization
                                .baseUri("/oauth2/authorization")
                        )
                        // 구글 콜백 엔드포인트(스프링 기본값)
                        .redirectionEndpoint(redirection -> redirection
                                .baseUri("/login/oauth2/code/*")
                        )
                        // 사용자 정보 엔드포인트(커스텀 OAuth2UserService 연결 시 확장)
                        // .userInfoEndpoint(userInfo -> userInfo.userService(customOAuth2UserService))
                        // 로그인 성공/실패 후 이동(핸들러로 JWT 발급/리다이렉트 확장 가능)
                        .defaultSuccessUrl("/", true)
                        .failureUrl("/login?error")
                )

                .logout(logout -> logout
                        .logoutUrl("/logout")
                        .logoutSuccessUrl("/")
                        .deleteCookies("JSESSIONID")
                        .clearAuthentication(true)
                        .invalidateHttpSession(true)
                )

                .build();
    }

    /* 정적 리소스는 보안 필터 체인 무시 */
    @Bean
    public WebSecurityCustomizer webSecurityCustomizer() {
        return web -> web.ignoring().requestMatchers(
                PathRequest.toStaticResources().atCommonLocations()
        );
    }

    @Bean
    public BCryptPasswordEncoder bCryptPasswordEncoder() {
        return new BCryptPasswordEncoder();
    }

    /* CORS 정책 설정 */
    @Bean
    public CorsConfigurationSource corsConfigurationSource() {
        CorsConfiguration configuration = new CorsConfiguration();
        configuration.setAllowedOrigins(corsProperties.allowedOrigins());
        configuration.setAllowedMethods(corsProperties.allowedMethods());
        configuration.setAllowedHeaders(corsProperties.allowedHeaders());
        configuration.setAllowCredentials(corsProperties.allowCredentials());
        configuration.setExposedHeaders(corsProperties.exposedHeaders());
        configuration.setMaxAge(corsProperties.maxAge());

        UrlBasedCorsConfigurationSource source = new UrlBasedCorsConfigurationSource();
        source.registerCorsConfiguration("/**", configuration);
        return source;
    }
}