#pragma once
#include <Arduino.h>

// ============================================================
//  CONFIGURACAO  (edite apenas esta parte)
// ============================================================

// 1) Endereco da API (deixe UMA linha ativa).
//    Rede local: use o IP do computador que roda o backend ("ipconfig" no
//    Windows). NAO use "localhost": no ESP, localhost seria o proprio ESP.
//    Tunel: link do VS Code (porta com visibilidade Public) + a rota da API.
// constexpr const char* SERVER_URL = "http://192.168.1.25:8080/api/v1/readings";
constexpr const char* SERVER_URL = "https://3rz2s3fp-8080.brs.devtunnels.ms/api/v1/readings";

// 2) Sensor conectado. Descomente UMA opcao.
#define SENSOR_DHT22
// #define SENSOR_AHT20
// #define SENSOR_SIMULADO      // sem sensor: gera valores de teste

// 3) Nome do dispositivo no dashboard (opcional).
//    Padrao: "<placa>-<sensor>", por exemplo "esp8266-aht20".
// #define DEVICE_ID "freezer-01"

// 4) Tempos
constexpr unsigned long INTERVALO_ENVIO_MS = 10000;  // entre envios (minimo 2000)
constexpr unsigned long TIMEOUT_WIFI_MS    = 20000;  // espera pelo Wi-Fi no boot
constexpr uint16_t      TIMEOUT_HTTP_MS    = 5000;   // espera pela resposta da API

// 5) Pinos (opcional). Descomente para trocar o padrao da placa.
// #define PIN_DHT 4
// #define PIN_SDA 4
// #define PIN_SCL 5

// ============================================================
//  DERIVADOS E VERIFICACOES  (nao precisa mexer daqui para baixo)
// ============================================================

#if (defined(SENSOR_DHT22) + defined(SENSOR_AHT20) + defined(SENSOR_SIMULADO)) != 1
  #error "Escolha exatamente UM sensor em config.h."
#endif

#if defined(SENSOR_DHT22)
  #define SENSOR_NAME "dht22"
#elif defined(SENSOR_AHT20)
  #define SENSOR_NAME "aht20"
#else
  #define SENSOR_NAME "simulado"
#endif

#if defined(ESP8266)
  #define BOARD_NAME "esp8266"
#else
  #define BOARD_NAME "esp32"
#endif

#ifndef DEVICE_ID
  #define DEVICE_ID BOARD_NAME "-" SENSOR_NAME
#endif

// Pino de dados do DHT22 (padrao por placa)
#ifndef PIN_DHT
  #if defined(ESP8266)
    #define PIN_DHT 14   // D5
  #elif defined(CONFIG_IDF_TARGET_ESP32C3)
    #define PIN_DHT 10
  #else
    #define PIN_DHT 4
  #endif
#endif

#if defined(PIN_SDA) != defined(PIN_SCL)
  #error "Defina PIN_SDA e PIN_SCL juntos."
#endif

static_assert(INTERVALO_ENVIO_MS >= 2000, "Use um intervalo de pelo menos 2 s.");