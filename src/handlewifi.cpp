#include "handlewifi.h" 
#include <WiFi.h> // Correção: Usar <WiFi.h> padrão do ESP32
#include "Arduino.h"

const unsigned long intervalForConnection = 5000;
const unsigned long intervalForReconnection = 5000;

// Credenciais atualizadas
const char *SSID = "SALA 25";
const char *password = "info@134";

void connectionWifi() {
    Serial.printf("Conectando ao wi-fi: %s", SSID);

    WiFi.begin(SSID, password);
    
    unsigned long initialTime = millis();

    while (WiFi.status() != WL_CONNECTED && millis() - initialTime < intervalForConnection)
    {
        Serial.print(".");
        delay(100);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("\nA conexão foi realizada com sucesso.\n");
        Serial.print("O endereço IP da conexão é \n");
        Serial.print(WiFi.localIP());
        Serial.println();
    } else {
        Serial.print("\nFalha ao conectar-se com a rede.\n");
    }
}

void reconnectionWifi() {
    unsigned long actualTime = millis();
    // Correção IMPORTANTE: 'static' mantém o valor da variável entre as chamadas da função.
    // Sem 'static', ela resetaria para 0 toda vez, quebrando a lógica de intervalo.
    static unsigned long lastTime = 0;

    if (actualTime - lastTime > intervalForReconnection) {
        lastTime = actualTime; // Atualiza o tempo da última verificação

        if (WiFi.status() != WL_CONNECTED) {
            Serial.print("Conexão perdida. Tentando reconectar...");
            // Tenta reconectar chamando WiFi.begin novamente ou a função de conexão
            WiFi.disconnect(); 
            WiFi.reconnect();
        }
    }
}