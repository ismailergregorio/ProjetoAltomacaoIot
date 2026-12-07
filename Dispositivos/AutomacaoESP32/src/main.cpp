
#include <Arduino.h>

#include "config/ConfigManager.h"
#include "network/AccessPoint.h"
#include "network/WiFiManager.h"
#include "webserver/WebServerManager.h"
#include "telemetry/TelemetryManager.h"
#include "mqtt/MqttManager.h"
#include "device/ThisDevice.h"

ThisDevice thisDevice;
TelemetryManager telemetry;
ConfigManager config;
WiFiManager wifiManager;

const char* WIFI_SSID = thisDevice.getDeviceName().c_str();
const char* WIFI_PASSWORD = "IotConfig123";

AccessPoint accessPoint(WIFI_SSID, WIFI_PASSWORD);

MqttManager mqttManager(
    "192.168.100.5",  // IP do broker Mosquitto
    1883,             // Porta MQTT
    thisDevice.getDeviceId().c_str(),      // Identificador do dispositivo
    telemetry
);

WebServerManager webServer(
    config,
    wifiManager,
    mqttManager,
    WIFI_SSID,
    WIFI_PASSWORD
);

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println("Inicializando sistema IoT...");

    thisDevice.setDeviceId("esp32-001");
    thisDevice.setDeviceName("ESP32 Device");
    thisDevice.setDeviceType("IoT Device");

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
