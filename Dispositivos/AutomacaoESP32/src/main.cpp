
#include <Arduino.h>

#include "network/AccessPoint.h"
#include "webserver/WebServerManager.h"

const char* WIFI_SSID = "IOT-ESP32-001";
const char* WIFI_PASSWORD = "IotConfig123";

AccessPoint accessPoint(WIFI_SSID, WIFI_PASSWORD);

WebServerManager webServer;

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("         SISTEMA IOT");
    Serial.println("================================");

    if (accessPoint.begin()) {

        webServer.begin();

        Serial.println("Sistema pronto!");
        Serial.println("Acesse: http://192.168.4.1");

    } else {

        Serial.println("Falha ao iniciar Access Point!");

    }
}

void loop() {

    webServer.handleClient();

}
