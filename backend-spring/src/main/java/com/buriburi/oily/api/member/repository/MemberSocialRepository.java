package com.buriburi.oily.api.member.repository;

import com.buriburi.oily.api.member.entity.MemberSocial;
import com.buriburi.oily.api.member.entity.SocialProvider;
import org.springframework.data.jpa.repository.JpaRepository;

import java.util.Optional;

public interface MemberSocialRepository extends JpaRepository<MemberSocial, Long> {
    Optional<MemberSocial> findByProviderNameAndProviderId(SocialProvider providerName, String providerId);
    Optional<MemberSocial> findByEmail(String email);
    boolean existsByProviderNameAndProviderId(SocialProvider providerName, String providerId);
}
