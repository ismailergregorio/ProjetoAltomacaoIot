
#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

class WiFiManager {

private:

    bool connecting = false;
    unsigned long connectionStart = 0;

    String apSSID;
    String apPassword;

public:

    void setAccessPoint(
        const String& ssid,
        const String& password
    ) {
        apSSID = ssid;
        apPassword = password;
    }

    void connect(
        const String& ssid,
        const String& password
    ) {

        WiFi.mode(WIFI_AP_STA);

        WiFi.begin(ssid.c_str(), password.c_str());

        connecting = true;
        connectionStart = millis();

        Serial.println("Conectando ao Wi-Fi externo...");
    }

    void update() {

        if (!connecting) return;

        if (WiFi.status() == WL_CONNECTED) {

            connecting = false;

            Serial.println("Wi-Fi conectado!");
            Serial.println(WiFi.localIP());

            WiFi.softAPdisconnect(true);
            WiFi.mode(WIFI_STA);

            return;
        }

        if (millis() - connectionStart >= 20000) {

            connecting = false;

            Serial.println("Falha na conexão Wi-Fi.");
            Serial.println("Restaurando Access Point...");

            WiFi.disconnect();

            WiFi.mode(WIFI_AP);

            WiFi.softAP(
                apSSID.c_str(),
                apPassword.c_str()
            );
        }
    }

    bool isConnected() {
        return WiFi.status() == WL_CONNECTED;
    }

    bool isConnecting() {
        return connecting;
    }

    String getLocalIP() {
        return WiFi.localIP().toString();
    }
};

#endif
