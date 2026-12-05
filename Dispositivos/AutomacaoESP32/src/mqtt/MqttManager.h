
#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include "../telemetry/TelemetryManager.h"

class MqttManager
{
private:
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    TelemetryManager &telemetry;

    String brokerAddress;
    String deviceId;
    int brokerPort; 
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

    static MqttManager *&instance()
    {
        static MqttManager *pointer = nullptr;
        return pointer;
    }

    static void mqttCallback(char *topic, byte *payload, unsigned int length)
    {
        if (instance() != nullptr)
        {
            instance()->handleMessage(topic, payload, length);
        }
    }

    // Publica uma resposta simples
    bool publishResponse(
        const String &commandId,
        const String &command,
        bool success,
        const String &message)
    {
        if (!mqttClient.connected())
        {
            Serial.println("MQTT desconectado. Resposta nao enviada.");
            return false;
        }

        JsonDocument doc;

        doc["id"] = commandId;
        doc["command"] = command;
        doc["success"] = success;
        doc["message"] = message;

        String response;
        serializeJson(doc, response);

        bool published = mqttClient.publish(
            responseTopic.c_str(),
            response.c_str());

        if (published)
        {
            Serial.println("Resposta MQTT enviada:");
            Serial.println(response);
        }
        else
        {
            Serial.println("Falha ao publicar resposta MQTT.");
        }

        return published;
    }

    // Publica telemetria
    bool publishTelemetry()
    {
        if (!mqttClient.connected())
        {
            Serial.println("MQTT desconectado. Telemetria nao enviada.");
            return false;
        }

        String payload = telemetry.getTelemetry();

        bool published = mqttClient.publish(
            telemetryTopic.c_str(),
            payload.c_str());

        if (published)
        {
            Serial.println("Telemetria publicada:");
            Serial.println(payload);
        }
        else
        {
            Serial.println("Falha ao publicar telemetria.");
        }

        return published;
    }

    // Consulta status do dispositivo
    void handleGetStatus(const String &commandId)
    {
        JsonDocument response;

        response["id"] = commandId;
        response["command"] = "get_status";
        response["success"] = true;
        response["message"] = "Status consultado.";

        JsonObject data = response["data"].to<JsonObject>();

        bool connected = WiFi.status() == WL_CONNECTED;

        data["wifi_connected"] = connected;
        data["ip"] = connected
                         ? WiFi.localIP().toString()
                         : WiFi.softAPIP().toString();

        data["wifi_rssi"] = connected ? WiFi.RSSI() : 0;
        data["uptime_seconds"] = millis() / 1000;

        String payload;
        serializeJson(response, payload);

        bool published = mqttClient.publish(
            responseTopic.c_str(),
            payload.c_str());

        if (published)
        {
            Serial.println("Status enviado:");
            Serial.println(payload);
        }
        else
        {
            Serial.println("Falha ao publicar status.");
        }
    }

    // Processa mensagens recebidas
    void handleMessage(
        char *topic,
        byte *payload,
        unsigned int length)
    {
        String receivedTopic = String(topic);

        if (receivedTopic != commandTopic)
        {
            return;
        }

        String message;
        message.reserve(length + 1);

        for (unsigned int i = 0; i < length; i++)
        {
            message += (char)payload[i];
        }

        Serial.println("Comando MQTT recebido:");
        Serial.println(message);

        JsonDocument doc;

        DeserializationError error = deserializeJson(doc, message);

        // Valida o JSON
        if (error)
        {
            Serial.println("Erro: JSON invalido.");

            publishResponse(
                "",
                "",
                false,
                "JSON invalido.");

            return;
        }

        // Exige um objeto JSON
        if (!doc.is<JsonObject>())
        {
            Serial.println("Erro: JSON deve ser um objeto.");

            publishResponse(
                "",
                "",
                false,
                "Payload deve ser um objeto JSON.");

            return;
        }

        // Valida os campos obrigatorios
        if (!doc["id"].is<const char *>() ||
            !doc["command"].is<const char *>())
        {

            Serial.println("Erro: campos obrigatorios ausentes.");

            publishResponse(
                "",
                "",
                false,
                "Campos id e command sao obrigatorios.");

            return;
        }

        String commandId = doc["id"].as<String>();
        String command = doc["command"].as<String>();

        // Impede campos vazios ou excessivamente grandes
        if (commandId.length() == 0 ||
            commandId.length() > 64 ||
            command.length() == 0 ||
            command.length() > 32)
        {

            Serial.println("Erro: id ou command invalido.");

            publishResponse(
                commandId,
                command,
                false,
                "ID ou comando invalido.");

            return;
        }

        // Executa os comandos reconhecidos
        if (command == "ping")
        {

            publishResponse(
                commandId,
                command,
                true,
                "pong");
        }
        else if (command == "get_status")
        {

            handleGetStatus(commandId);
        }
        else if (command == "get_telemetry")
        {

            bool published = publishTelemetry();

            publishResponse(
                commandId,
                command,
                published,
                published
                    ? "Telemetria publicada."
                    : "Falha ao publicar telemetria.");
        }
        else
        {

            Serial.println("Comando nao reconhecido.");

            publishResponse(
                commandId,
                command,
                false,
                "Comando nao reconhecido.");
        }
    }

    // Conecta ao broker
    void connectMqtt()
    {
        if (WiFi.status() != WL_CONNECTED)
        {
            return;
        }

        String clientId = "ESP32-" + deviceId;

        Serial.println("Conectando ao broker MQTT...");

        bool connected;

        if (username.length() > 0)
        {

            connected = mqttClient.connect(
                clientId.c_str(),
                username.c_str(),
                password.c_str(),
                statusTopic.c_str(),
                1,
                true,
                "offline");
        }
        else
        {

            connected = mqttClient.connect(
                clientId.c_str(),
                statusTopic.c_str(),
                1,
                true,
                "offline");
        }

        if (connected)
        {
            Serial.println("MQTT conectado!");

            mqttClient.publish(
                statusTopic.c_str(),
                "online",
                true);

            bool subscribed = mqttClient.subscribe(
                commandTopic.c_str(),
                1);

            if (subscribed)
            {
                Serial.println("Inscrito no topico de comandos!");
            }
            else
            {
                Serial.println("Falha ao assinar topico de comandos.");
            }

            publishTelemetry();
        }
        else
        {
            Serial.print("Falha MQTT. Estado: ");
            Serial.println(mqttClient.state());
        }
    }

public:
    MqttManager(
        const String &broker,
        int port,
        const String &id,
        TelemetryManager &telemetryManager)
        : mqttClient(wifiClient),
          telemetry(telemetryManager),
          brokerAddress(broker),
          brokerPort(port),
          deviceId(id)
    {

        telemetryTopic = "iot/" + deviceId + "/telemetry";
        statusTopic = "iot/" + deviceId + "/status";
        commandTopic = "iot/" + deviceId + "/command";
        responseTopic = "iot/" + deviceId + "/response";

        mqttClient.setServer(brokerAddress.c_str(), brokerPort);
        mqttClient.setBufferSize(512);
        mqttClient.setCallback(mqttCallback);

        instance() = this;
    }

    void setCredentials(
        const String &user,
        const String &pass)
    {
        username = user;
        password = pass;
    }

    void begin()
    {
        Serial.println("Gerenciador MQTT inicializado.");
    }

    void update()
    {
        if (WiFi.status() != WL_CONNECTED)
        {
            return;
        }

        if (!mqttClient.connected())
        {

            unsigned long now = millis();

            if (now - lastReconnectAttempt >= reconnectInterval)
            {
                lastReconnectAttempt = now;
                connectMqtt();
            }

            return;
        }

        mqttClient.loop();

        unsigned long now = millis();

        if (now - lastTelemetryPublish >= telemetryInterval)
        {
            lastTelemetryPublish = now;
            publishTelemetry();
        }
    }

    bool isConnected()
    {
        return mqttClient.connected();
    }
    String getConfig()
    {
        JsonDocument doc;

        doc["broker_address"] = brokerAddress;
        doc["port"] = brokerPort;
        doc["device_id"] = deviceId;

        doc["username"] = username;
        doc["password_configured"] = username.length() > 0;

        doc["telemetry_topic"] = telemetryTopic;
        doc["status_topic"] = statusTopic;
        doc["command_topic"] = commandTopic;
        doc["response_topic"] = responseTopic;

        doc["connected"] = mqttClient.connected();

        String response;
        serializeJson(doc, response);

        return response;
    }
};

#endif
