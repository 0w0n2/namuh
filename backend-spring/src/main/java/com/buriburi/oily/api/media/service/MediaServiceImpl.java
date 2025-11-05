package com.buriburi.oily.api.media.service;

import com.buriburi.oily.global.support.S3Uploader;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
@RequiredArgsConstructor
public class MediaServiceImpl implements MediaService {
    private final S3Uploader s3Uploader;

    @Override
    @Transactional(readOnly = true)
    public boolean healthCheck() {
        return s3Uploader.healthCheck();
    }
}
