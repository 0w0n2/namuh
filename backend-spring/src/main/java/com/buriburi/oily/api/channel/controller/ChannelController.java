package com.buriburi.oily.api.channel.controller;

import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RequestMapping("/v1/channels")
@Tag(name = "WebRTC Channel")
@RequiredArgsConstructor
@RestController
public class ChannelController {

}
