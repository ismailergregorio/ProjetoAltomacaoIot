
#ifndef ACCESS_POINT_H
#define ACCESS_POINT_H

#include <Arduino.h>
#include <WiFi.h>

class AccessPoint {

private:
    const char* ssid;
    const char* password;

public:

    AccessPoint(const char* networkName, const char* networkPassword) {
        ssid = networkName;
        password = networkPassword;
    }

    bool begin() {

        // Configura o modo Access Point
        WiFi.mode(WIFI_AP);

        // Configura o endereço IP
        IPAddress localIP(192, 168, 4, 1);
        IPAddress gateway(192, 168, 4, 1);
        IPAddress subnet(255, 255, 255, 0);

        WiFi.softAPConfig(localIP, gateway, subnet);

        // Inicia a rede Wi-Fi
        bool started = WiFi.softAP(ssid, password);

        if (started) {
            Serial.println("Access Point iniciado!");
            Serial.print("SSID: ");
            Serial.println(ssid);

            Serial.print("IP: ");
            Serial.println(WiFi.softAPIP());

            return true;
        }

        Serial.println("Erro ao iniciar Access Point!");

        return false;
    }

    void stop() {
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_OFF);

        Serial.println("Access Point encerrado.");
    }

    int connectedDevices() {
        return WiFi.softAPgetStationNum();
    }
};

#endif
