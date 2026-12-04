
#ifndef TELEMETRY_MANAGER_H
#define TELEMETRY_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>

class TelemetryManager {

private:

    unsigned long startTime;

public:

    TelemetryManager() {
        startTime = millis();
    }

    String getTelemetry() {

        JsonDocument doc;

        // Identificação
        doc["device"] = ESP.getChipModel();
        doc["chip_revision"] = ESP.getChipRevision();
        doc["cpu_frequency_mhz"] = ESP.getCpuFreqMHz();

        // Memória
        doc["heap_free"] = ESP.getFreeHeap();
        doc["heap_minimum"] = ESP.getMinFreeHeap();
        doc["heap_size"] = ESP.getHeapSize();

        // Flash
        doc["flash_size"] = ESP.getFlashChipSize();

        // Tempo de funcionamento
        unsigned long uptime = millis() / 1000;

        doc["uptime_seconds"] = uptime;

        // Estado Wi-Fi
        bool connected = WiFi.status() == WL_CONNECTED;

        doc["wifi_connected"] = connected;

        if (connected) {

            doc["wifi_ssid"] = WiFi.SSID();
            doc["wifi_rssi"] = WiFi.RSSI();
            doc["ip"] = WiFi.localIP().toString();

        } else {

            doc["wifi_ssid"] = nullptr;
            doc["wifi_rssi"] = nullptr;
            doc["ip"] = WiFi.softAPIP().toString();

        }

        // Access Point
        wifi_mode_t mode = WiFi.getMode();

        bool apActive =
            mode == WIFI_AP || mode == WIFI_AP_STA;

        doc["ap_active"] = apActive;

        doc["ap_clients"] =
            apActive ? WiFi.softAPgetStationNum() : 0;

        // Serialização JSON
        String response;

        serializeJson(doc, response);

        return response;
    }
};

#endif
