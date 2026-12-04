
#ifndef WEB_SERVER_MANAGER_H
#define WEB_SERVER_MANAGER_H

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <FS.h>

#include "../config/ConfigManager.h"
#include "../network/WiFiManager.h"
#include "../telemetry/TelemetryManager.h"

class WebServerManager {

private:

    WebServer server;
    ConfigManager& config;
    WiFiManager& wifiManager;

    String apSSID;
    String apPassword;

    // Identifica o tipo de arquivo
    String getContentType(const String& filename) {

        if (filename.endsWith(".html")) return "text/html";
        if (filename.endsWith(".css")) return "text/css";
        if (filename.endsWith(".js")) return "application/javascript";
        if (filename.endsWith(".json")) return "application/json";
        if (filename.endsWith(".png")) return "image/png";
        if (filename.endsWith(".jpg")) return "image/jpeg";
        if (filename.endsWith(".jpeg")) return "image/jpeg";
        if (filename.endsWith(".gif")) return "image/gif";
        if (filename.endsWith(".svg")) return "image/svg+xml";
        if (filename.endsWith(".ico")) return "image/x-icon";
        if (filename.endsWith(".woff")) return "font/woff";
        if (filename.endsWith(".woff2")) return "font/woff2";
        if (filename.endsWith(".ttf")) return "font/ttf";

        return "application/octet-stream";
    }

    // Disponibiliza os arquivos do LittleFS
    void handleStaticFile() {

        String path = server.uri();

        // Impede tentativa de acessar caminhos superiores
        if (path.indexOf("..") >= 0) {
            server.send(400, "text/plain", "Caminho invalido");
            return;
        }

        if (path == "/") {
            path = "/index.html";
        }

        File file = LittleFS.open(path, "r");

        if (!file || file.isDirectory()) {
            if (file) file.close();

            server.send(404, "text/plain", "Arquivo nao encontrado");
            return;
        }

        String contentType = getContentType(path);

        server.streamFile(file, contentType);

        file.close();
    }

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

        // Inicializa LittleFS
        if (!LittleFS.begin(false)) {
            Serial.println("Erro ao montar LittleFS!");
        } else {
            Serial.println("LittleFS iniciado!");

            Serial.print("Espaco total: ");
            Serial.println(LittleFS.totalBytes());

            Serial.print("Espaco utilizado: ");
            Serial.println(LittleFS.usedBytes());
        }

        // Página inicial
        server.on("/", HTTP_GET, [this]() {
            handleStaticFile();
        });

        // Configuração Wi-Fi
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

            // Salva credenciais
            config.saveWiFi(ssid, password);

            server.send(202, "application/json",
                "{\"message\":\"Configuracao recebida. Conectando...\"}");

            wifiManager.connect(ssid, password);
        });

        // Status Wi-Fi
        server.on("/api/wifi/status", HTTP_GET, [this]() {

            JsonDocument doc;

            doc["connected"] = wifiManager.isConnected();
            doc["connecting"] = wifiManager.isConnecting();
            doc["ip"] = wifiManager.getLocalIP();

            String response;
            serializeJson(doc, response);

            server.send(200, "application/json", response);
        });

        // Remover configuração Wi-Fi
        server.on("/api/wifi/config", HTTP_DELETE, [this]() {

            config.clearWiFiConfig();

            server.send(200, "application/json",
                "{\"message\":\"Configuracao removida\"}");
        });

        // Telemetria
        registerTelemetryRoute();

        // Arquivos estáticos e rotas não encontradas
        server.onNotFound([this]() {

            String path = server.uri();

            // APIs inexistentes continuam retornando JSON 404
            if (path.startsWith("/api/")) {
                server.send(404, "application/json",
                    "{\"error\":\"Rota nao encontrada\"}");
                return;
            }

            // Arquivos HTML, CSS, JS, imagens etc.
            handleStaticFile();
        });

        server.begin();

        Serial.println("Servidor HTTP iniciado!");
    }

    void handleClient() {
        server.handleClient();
    }

    // Rota de telemetria
    void registerTelemetryRoute() {

        server.on("/api/telemetry", HTTP_GET, [this]() {

            TelemetryManager telemetry;

            String response = telemetry.getTelemetry();

            server.send(
                200,
                "application/json",
                response
            );

        });
    }

};

#endif
