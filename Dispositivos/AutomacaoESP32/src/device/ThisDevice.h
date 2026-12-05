#ifndef THIS_DEVICE_H
#define THIS_DEVICE_H

#include <Arduino.h>
#include <ArduinoJson.h>

class ThisDevice {
    private:
        String deviceId;
        String deviceName;
        String deviceType;
    
    public:
        ThisDevice() {
            deviceId = "esp32-001";
            deviceName = "ESP32 Device";
            deviceType = "IoT Device";
        }

        String getDeviceId() {
            return deviceId;
        }

        void setDeviceId(const String& id) {
            deviceId = id;
        }

        String getDeviceName() {
            return deviceName;
        }

        void setDeviceName(const String& name) {
            deviceName = name;
        }

        String getDeviceType() {
            return deviceType;
        }

        void setDeviceType(const String& type) {
            deviceType = type;
        }

        String getThisDevice() {

            JsonDocument doc;

            doc["device_id"] = deviceId;
            doc["device_name"] = deviceName;
            doc["device_type"] = deviceType;

            String resposta;
            serializeJson(doc,resposta);
            
            return resposta;
        }
};

#endif