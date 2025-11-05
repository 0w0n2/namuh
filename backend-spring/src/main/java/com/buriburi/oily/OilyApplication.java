package com.buriburi.oily;

import io.swagger.v3.oas.annotations.OpenAPIDefinition;
import io.swagger.v3.oas.annotations.servers.Server;
import org.springframework.boot.SpringApplication;
import org.springframework.boot.autoconfigure.SpringBootApplication;

@SpringBootApplication
@OpenAPIDefinition(servers = {
        @Server(url= "/spring")
})
public class OilyApplication {
    public static void main(String[] args) {
        SpringApplication.run(OilyApplication.class, args);
    }

}
