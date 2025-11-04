package com.buriburi.oily.global.config;

import org.eclipse.paho.client.mqttv3.MqttAsyncClient;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;
import org.springframework.integration.annotation.ServiceActivator;
import org.springframework.integration.channel.DirectChannel;
import org.springframework.integration.core.MessageProducer;
import org.springframework.integration.mqtt.inbound.MqttPahoMessageDrivenChannelAdapter;
import org.springframework.integration.mqtt.support.DefaultPahoMessageConverter;
import org.springframework.integration.mqtt.support.MqttHeaders;
import org.springframework.messaging.Message;
import org.springframework.messaging.MessageChannel;
import org.springframework.messaging.MessageHandler;
import org.springframework.messaging.MessagingException;

@Configuration
public class MqttConfig {

    private static final String MQTT_CLIENT_ID = MqttAsyncClient.generateClientId(); // 클라이언트 고유식볋자

    @Value("${spring.mqtt.broken-url}")
    private String BROKER_URL; // 브로커 주소

    @Value("${spring.mqtt.topic}")
    private String TOPIC; // Topic

    @Bean
    public MessageChannel mqttInputChannel() {
        // Point to Point Channel 중 가장 기본
        // messageHandler에게 Message를 전송
        // DirectChannel을 구독하는 핸들러 하나에게만 브로드 캐스트

        // PublishSubscribeChannel은 Publish/Subscribe Channel로
        // 해당 채널을 구독한 모든 핸들러에게 브로드 캐스트
        return new DirectChannel();
    }

    @Bean
    public MessageProducer inbound() {
        // 메시지 수신을 위한 채널을 구성
        // 생성자를 통해 topic을 여러개 추가할 수 있음.
        // addTopic() 메서드도 존재함.
        MqttPahoMessageDrivenChannelAdapter adapter =
                new MqttPahoMessageDrivenChannelAdapter(BROKER_URL, MQTT_CLIENT_ID, TOPIC);

        adapter.setCompletionTimeout(5000); // 메시지 처리가 5초를 초과하면 타임아웃으로 간주
        adapter.setConverter(new DefaultPahoMessageConverter()); // MQTT 메시지를 Spring Integration 메시지로 변환
        adapter.setQos(1);  // Qos 설정
        adapter.setOutputChannel(mqttInputChannel()); // Spring Integration 채널 설정
        return adapter;
    }

    @Bean
    @ServiceActivator(inputChannel = "mqttInputChannel")
    public MessageHandler messageHandler() {
        // MQTT 클라이언트에 의해 수신된 페이로드는
        // Broker -> inbound ➤ mqttInputChannel ➤ MessageHandler
        // 순으로 이동되어 MessageHandle에서 메시지를 확인할 수 있음.

        return new MessageHandler() {

            @Override
            public void handleMessage(Message<?> message) throws MessagingException {
                // TODO Auto-generated method stub
                System.out.println(message.getHeaders());
                System.out.println("Topic: " + message.getHeaders().get(MqttHeaders.RECEIVED_TOPIC));
                System.out.println("Payload: " + message.getPayload());
            }
        };
    }
}