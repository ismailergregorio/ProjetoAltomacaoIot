
#include <Arduino.h>

#include "config/ConfigManager.h"
#include "network/AccessPoint.h"
#include "network/WiFiManager.h"
#include "webserver/WebServerManager.h"
#include "telemetry/TelemetryManager.h"
#include "mqtt/MqttManager.h"

const char* WIFI_SSID = "IOT-ESP32-001";
const char* WIFI_PASSWORD = "IotConfig123";

TelemetryManager telemetry;

MqttManager mqttManager(
    "192.168.100.5",  // IP do broker Mosquitto
    1883,             // Porta MQTT
    "esp32-001",      // Identificador do dispositivo
    telemetry
);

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
    mqttManager.setCredentials("iotuser", "1234");
    // Inicia gerenciador MQTT
    mqttManager.begin();
}

void loop() {

    webServer.handleClient();

    wifiManager.update();

    mqttManager.update();
}
