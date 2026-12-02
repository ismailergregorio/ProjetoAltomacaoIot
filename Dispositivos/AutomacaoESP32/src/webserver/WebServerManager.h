
#ifndef WEB_SERVER_MANAGER_H
#define WEB_SERVER_MANAGER_H

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include <ArduinoJson.h>

#include "../config/ConfigManager.h"
#include "../network/WiFiManager.h"

class WebServerManager {

private:

    WebServer server;
    ConfigManager& config;
    WiFiManager& wifiManager;

    String apSSID;
    String apPassword;

public:

    WebServerManager(
        ConfigManager& configManager,
        WiFiManager& wifi,
        const String& networkSSID,
        const String& networkPassword
    ) :
        server(80),
        config(configManager),
        wifiManager(wifi),
        apSSID(networkSSID),
        apPassword(networkPassword) {}

    void begin() {

        // Rota de configuração Wi-Fi
        server.on("/api/wifi/config", HTTP_POST, [this]() {

            JsonDocument doc;

            DeserializationError error =
                deserializeJson(doc, server.arg("plain"));

            if (error) {
                server.send(400, "application/json",
                    "{\"error\":\"JSON invalido\"}");
                return;
            }

            String ssid = doc["ssid"] | "";
            String password = doc["password"] | "";

            if (ssid.length() == 0 || ssid.length() > 32 ||
                password.length() < 8 || password.length() > 63) {

                server.send(400, "application/json",
                    "{\"error\":\"SSID ou senha invalidos\"}");
                return;
            }

            // Salva as credenciais
            config.saveWiFi(ssid, password);

            server.send(202, "application/json",
                "{\"message\":\"Configuracao recebida. Conectando...\"}");

            // Inicia conexão sem desligar imediatamente o AP
            wifiManager.connect(ssid, password);
        });

        // Status da conexão
        server.on("/api/wifi/status", HTTP_GET, [this]() {

            JsonDocument doc;

            doc["connected"] = wifiManager.isConnected();
            doc["connecting"] = wifiManager.isConnecting();
            doc["ip"] = wifiManager.getLocalIP();

            String response;
            serializeJson(doc, response);

            server.send(200, "application/json", response);
        });

        // Apagar configuração
        server.on("/api/wifi/config", HTTP_DELETE, [this]() {

            config.clearWiFiConfig();

            server.send(200, "application/json",
                "{\"message\":\"Configuracao removida\"}");
        });

        // Rota não encontrada
        server.onNotFound([this]() {
            server.send(404, "application/json",
                "{\"error\":\"Rota nao encontrada\"}");
        });

        server.begin();

        Serial.println("Servidor HTTP iniciado!");
    }

    void handleClient() {
        server.handleClient();
    }
};

#endif
