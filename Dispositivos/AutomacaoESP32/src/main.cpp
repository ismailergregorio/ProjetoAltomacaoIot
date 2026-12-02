
#include <Arduino.h>

#include "config/ConfigManager.h"
#include "network/AccessPoint.h"
#include "network/WiFiManager.h"
#include "webserver/WebServerManager.h"

const char* WIFI_SSID = "IOT-ESP32-001";
const char* WIFI_PASSWORD = "IotConfig123";

ConfigManager config;
WiFiManager wifiManager;

AccessPoint accessPoint(WIFI_SSID, WIFI_PASSWORD);

WebServerManager webServer(
    config,
    wifiManager,
    WIFI_SSID,
    WIFI_PASSWORD
);

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println("Inicializando sistema IoT...");

    config.begin();

    // Inicia rede de configuração
    accessPoint.begin();

    wifiManager.setAccessPoint(
        WIFI_SSID,
        WIFI_PASSWORD
    );

    // Inicia servidor HTTP
    webServer.begin();

    // Recupera configuração salva
    if (config.hasWiFiConfig()) {

        Serial.println("Configuracao encontrada.");

        wifiManager.connect(
            config.getSSID(),
            config.getPassword()
        );

    } else {

        Serial.println("Modo de configuracao ativo.");
    }
}

void loop() {

    webServer.handleClient();

    wifiManager.update();
}
