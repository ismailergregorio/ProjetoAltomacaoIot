
#ifndef WEB_SERVER_MANAGER_H
#define WEB_SERVER_MANAGER_H

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

class WebServerManager {

private:
    WebServer server;

public:

    WebServerManager() : server(80) {}

    void begin() {

        // Página inicial
        server.on("/", HTTP_GET, [this]() {

            server.send(
                200,
                "text/html",
                "<h1>ESP32 IoT</h1>"
                "<p>Servidor Web funcionando!</p>"
            );

        });

        // API de informações do dispositivo
        server.on("/api/device", HTTP_GET, [this]() {

            String json = "{";

            json += "\"device\":\"ESP32\",";
            json += "\"status\":\"online\",";
            json += "\"ip\":\"";
            json += WiFi.softAPIP().toString();
            json += "\",";
            json += "\"clients\":";
            json += String(WiFi.softAPgetStationNum());

            json += "}";

            server.send(
                200,
                "application/json",
                json
            );

        });

        server.begin();

        Serial.println("Servidor HTTP iniciado!");
    }

    void handleClient() {
        server.handleClient();
    }
};

#endif
