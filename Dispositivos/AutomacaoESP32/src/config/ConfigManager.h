
#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <Arduino.h>
#include <Preferences.h>

class ConfigManager {

private:
    Preferences preferences;

public:

    bool begin() {
        return preferences.begin("iot-config", false);
    }

    bool saveWiFi(String ssid, String password) {

        preferences.putString("wifi_ssid", ssid);
        preferences.putString("wifi_pass", password);

        return true;
    }

    String getSSID() {
        return preferences.getString("wifi_ssid", "");
    }

    String getPassword() {
        return preferences.getString("wifi_pass", "");
    }

    bool hasWiFiConfig() {
        return getSSID().length() > 0;
    }

    void clearWiFiConfig() {
        preferences.remove("wifi_ssid");
        preferences.remove("wifi_pass");
    }

    void end() {
        preferences.end();
    }
};

#endif
