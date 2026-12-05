
#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>

class WiFiManager
{
private:
    bool connecting = false;
    bool apActive = true;
    bool hasCredentials = false;

    String apSSID;
    String apPassword;

    String staSSID;
    String staPassword;

    unsigned long connectionStart = 0;
    unsigned long lastReconnectAttempt = 0;

    unsigned int reconnectAttempts = 0;

    const unsigned long connectionTimeout = 20000;
    const unsigned long reconnectInterval = 10000;

    const unsigned int maxReconnectAttempts = 3;

    // Inicia ou restaura o Access Point
    void startAccessPoint()
    {

        if (apActive)
            return;

        WiFi.mode(WIFI_AP_STA);

        IPAddress localIP(192, 168, 4, 1);
        IPAddress gateway(192, 168, 4, 1);
        IPAddress subnet(255, 255, 255, 0);

        WiFi.softAPConfig(localIP, gateway, subnet);

        bool started = WiFi.softAP(
            apSSID.c_str(),
            apPassword.c_str());

        if (started)
        {
            apActive = true;

            Serial.println("Access Point restaurado!");
            Serial.print("IP: ");
            Serial.println(WiFi.softAPIP());
        }
        else
        {
            Serial.println("Falha ao restaurar Access Point.");
        }
    }

    // Desativa o Access Point
    void stopAccessPoint()
    {

        if (!apActive)
            return;

        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);

        apActive = false;

        Serial.println("Access Point encerrado.");
    }

public:
    void setAccessPoint(
        const String &ssid,
        const String &password)
    {
        apSSID = ssid;
        apPassword = password;

        wifi_mode_t mode = WiFi.getMode();

        apActive = (mode == WIFI_AP || mode == WIFI_AP_STA);
    }

    // Inicia conexão com Wi-Fi externo
    void connect(
        const String &ssid,
        const String &password)
    {
        staSSID = ssid;
        staPassword = password;

        hasCredentials = true;

        WiFi.mode(WIFI_AP_STA);

        WiFi.begin(
            staSSID.c_str(),
            staPassword.c_str());

        connecting = true;
        connectionStart = millis();

        reconnectAttempts = 0;

        Serial.println("Conectando ao Wi-Fi externo...");
    }

    // Gerencia conexão e reconexão
    void update()
    {

        unsigned long now = millis();

        // Verifica conexão estabelecida
        if (WiFi.status() == WL_CONNECTED)
        {

            if (connecting || reconnectAttempts > 0)
            {
                Serial.println("Wi-Fi conectado!");
                Serial.print("IP: ");
                Serial.println(WiFi.localIP());
            }

            connecting = false;
            reconnectAttempts = 0;

            stopAccessPoint();

            return;
        }

        // Aguarda a primeira tentativa de conexão
        if (connecting)
        {

            if (now - connectionStart >= connectionTimeout)
            {

                connecting = false;

                Serial.println("Falha na conexao Wi-Fi.");
                Serial.println("Restaurando Access Point...");

                startAccessPoint();
            }

            return;
        }

        // Sem credenciais, não tenta reconectar
        if (!hasCredentials)
        {
            return;
        }

        // Aguarda o intervalo entre tentativas
        if (now - lastReconnectAttempt < reconnectInterval)
        {
            return;
        }

        lastReconnectAttempt = now;
        reconnectAttempts++;

        Serial.println("Wi-Fi desconectado!");
        Serial.print("Tentativa de reconexao: ");
        Serial.println(reconnectAttempts);

        WiFi.reconnect();

        // Após três tentativas, restaura o AP
        if (reconnectAttempts >= maxReconnectAttempts)
        {

            if (!apActive)
            {
                Serial.println("Restaurando Access Point para configuracao...");
                startAccessPoint();
            }
        }
    }

    bool isConnected()
    {
        return WiFi.status() == WL_CONNECTED;
    }

    bool isConnecting()
    {
        return connecting;
    }

    bool isAPActive()
    {
        return apActive;
    }

    String getLocalIP()
    {
        return WiFi.localIP().toString();
    }

    String redesDisponiveis()
    {
        JsonDocument doc;

        JsonArray redes = doc["redes"].to<JsonArray>();

        Serial.println("Procurando redes Wi-Fi...");

        int quantidade = WiFi.scanNetworks();

        doc["total"] = quantidade;

        if (quantidade < 0)
        {
            doc["success"] = false;
            doc["message"] = "Erro ao procurar redes Wi-Fi.";
        }
        else
        {
            doc["success"] = true;

            for (int i = 0; i < quantidade; i++)
            {
                JsonObject rede = redes.add<JsonObject>();

                rede["ssid"] = WiFi.SSID(i);
                rede["rssi"] = WiFi.RSSI(i);
                rede["channel"] = WiFi.channel(i);
                rede["encryption"] = (int)WiFi.encryptionType(i);

                delay(10);
            }

            doc["message"] = quantidade == 0
                                 ? "Nenhuma rede encontrada."
                                 : "Redes encontradas.";
        }

        WiFi.scanDelete();

        String response;
        serializeJson(doc, response);

        return response;
    }
};

#endif
