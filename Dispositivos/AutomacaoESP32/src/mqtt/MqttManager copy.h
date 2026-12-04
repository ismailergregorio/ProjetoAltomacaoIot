
#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "../telemetry/TelemetryManager.h"

class MqttManager {

private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;

    TelemetryManager& telemetry;

    String brokerAddress;
    String deviceId;
    String username;
    String password;

    String telemetryTopic;
    String statusTopic;
    String commandTopic;
    String responseTopic;

    unsigned long lastReconnectAttempt = 0;
    unsigned long lastTelemetryPublish = 0;

    const unsigned long reconnectInterval = 5000;
    const unsigned long telemetryInterval = 10000;

    // Instancia ativa para receber os callbacks MQTT
    static MqttManager*& instance() {
        static MqttManager* pointer = nullptr;
        return pointer;
    }

    // Callback estatico exigido pelo PubSubClient
    static void mqttCallback(
        char* topic,
        byte* payload,
        unsigned int length
    ) {
        if (instance() != nullptr) {
            instance()->handleMessage(topic, payload, length);
        }
    }

    // Envia resposta ao servidor
    void publishResponse(
        const String& commandId,
        const String& command,
        bool success,
        const String& message
    ) {
        JsonDocument doc;

        doc["id"] = commandId;
        doc["command"] = command;
        doc["success"] = success;
        doc["message"] = message;

        String response;
        serializeJson(doc, response);

        mqttClient.publish(
            responseTopic.c_str(),
            response.c_str()
        );

        Serial.println("Resposta MQTT enviada:");
        Serial.println(response);
    }

    // Publica telemetria
    void publishTelemetry() {
        if (!mqttClient.connected()) {
            return;
        }

        String payload = telemetry.getTelemetry();

        bool published = mqttClient.publish(
            telemetryTopic.c_str(),
            payload.c_str()
        );

        if (published) {
            Serial.println("Telemetria publicada:");
            Serial.println(payload);
        } else {
            Serial.println("Falha ao publicar telemetria.");
        }
    }

    // Consulta informações do dispositivo
    void handleGetStatus(const String& commandId) {
        JsonDocument response;

        response["id"] = commandId;
        response["command"] = "get_status";
        response["success"] = true;
        response["message"] = "Status consultado.";

        JsonObject data = response["data"].to<JsonObject>();

        data["wifi_connected"] =
            WiFi.status() == WL_CONNECTED;

        data["ip"] = WiFi.localIP().toString();

        data["wifi_rssi"] =
            WiFi.status() == WL_CONNECTED
            ? WiFi.RSSI()
            : 0;

        data["uptime_seconds"] = millis() / 1000;

        String payload;
        serializeJson(response, payload);

        mqttClient.publish(
            responseTopic.c_str(),
            payload.c_str()
        );

        Serial.println("Status enviado:");
        Serial.println(payload);
    }

    // Processa comandos recebidos
    void handleMessage(
        char* topic,
        byte* payload,
        unsigned int length
    ) {
        String receivedTopic = String(topic);

        if (receivedTopic != commandTopic) {
            return;
        }

        String message;

        for (unsigned int i = 0; i < length; i++) {
            message += (char)payload[i];
        }

        Serial.println("Comando MQTT recebido:");
        Serial.println(message);

        JsonDocument doc;

        DeserializationError error =
            deserializeJson(doc, message);

        if (error) {
            publishResponse(
                "",
                "",
                false,
                "JSON invalido."
            );
            return;
        }

        String commandId = doc["id"] | "";
        String command = doc["command"] | "";

        if (command == "ping") {

            publishResponse(
                commandId,
                command,
                true,
                "pong"
            );

        } else if (command == "get_status") {

            handleGetStatus(commandId);

        } else if (command == "get_telemetry") {

            publishTelemetry();

            publishResponse(
                commandId,
                command,
                true,
                "Telemetria publicada."
            );

        } else {

            publishResponse(
                commandId,
                command,
                false,
                "Comando nao reconhecido."
            );
        }
    }

    // Conecta ao broker
    void connectMqtt() {

        if (WiFi.status() != WL_CONNECTED) {
            return;
        }

        String clientId = "ESP32-" + deviceId;

        Serial.println("Conectando ao broker MQTT...");

        bool connected;

        if (username.length() > 0) {

            connected = mqttClient.connect(
                clientId.c_str(),
                username.c_str(),
                password.c_str(),
                statusTopic.c_str(),
                1,
                true,
                "offline"
            );

        } else {

            connected = mqttClient.connect(
                clientId.c_str(),
                statusTopic.c_str(),
                1,
                true,
                "offline"
            );
        }

        if (connected) {

            Serial.println("MQTT conectado!");

            mqttClient.publish(
                statusTopic.c_str(),
                "online",
                true
            );

            bool subscribed = mqttClient.subscribe(
                commandTopic.c_str(),
                1
            );

            if (subscribed) {
                Serial.println("Inscrito no topico de comandos!");
            } else {
                Serial.println("Falha ao assinar topico de comandos.");
            }

            publishTelemetry();

        } else {

            Serial.print("Falha MQTT. Estado: ");
            Serial.println(mqttClient.state());
        }
    }

public:

    MqttManager(
        const String& broker,
        int port,
        const String& id,
        TelemetryManager& telemetryManager
    ) :
        mqttClient(wifiClient),
        telemetry(telemetryManager),
        brokerAddress(broker),
        deviceId(id)
    {
        telemetryTopic = "iot/" + deviceId + "/telemetry";
        statusTopic = "iot/" + deviceId + "/status";
        commandTopic = "iot/" + deviceId + "/command";
        responseTopic = "iot/" + deviceId + "/response";

        mqttClient.setServer(brokerAddress.c_str(), port);
        mqttClient.setBufferSize(512);

        mqttClient.setCallback(mqttCallback);

        instance() = this;
    }

    void setCredentials(
        const String& user,
        const String& pass
    ) {
        username = user;
        password = pass;
    }

    void begin() {
        Serial.println("Gerenciador MQTT inicializado.");
    }

    void update() {

        if (WiFi.status() != WL_CONNECTED) {
            return;
        }

        if (!mqttClient.connected()) {

            unsigned long now = millis();

            if (now - lastReconnectAttempt >= reconnectInterval) {
                lastReconnectAttempt = now;
                connectMqtt();
            }

            return;
        }

        mqttClient.loop();

        unsigned long now = millis();

        if (now - lastTelemetryPublish >= telemetryInterval) {

            lastTelemetryPublish = now;

            publishTelemetry();
        }
    }

    bool isConnected() {
        return mqttClient.connected();
    }
};

#endif
