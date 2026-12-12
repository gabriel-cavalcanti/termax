/*
 * Termometro Wi-Fi -> API HTTP
 * ESP32 / ESP8266  +  DHT22 / AHT20 / sensor simulado
 *
 * A cada INTERVALO_ENVIO_MS o dispositivo le temperatura e umidade e envia
 * para a API (http:// ou https://) um POST com JSON:
 *     {"deviceId":"esp32-dht22","temperature":25.4,"humidity":58.0}
 *
 * Arquivos do sketch (abas):
 *   config.h     configuracao: URL da API, sensor, tempos
 *   secrets.h    SSID e senha do Wi-Fi (copie de secrets.example.h; fica fora do Git)
 *   sensor.ino   leitura do sensor
 *   rede.ino     conexao Wi-Fi
 *   api.ino      envio HTTP
 *
 * Bibliotecas (Gerenciador de Bibliotecas da Arduino IDE):
 *   DHT22 -> "DHT sensor library" + "Adafruit Unified Sensor" (Adafruit)
 *   AHT20 -> "Adafruit AHTX0"
 */

#if defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <WiFiClientSecure.h>
  #include <ESP8266HTTPClient.h>
#elif defined(ESP32)
  #include <WiFi.h>
  #include <WiFiClientSecure.h>
  #include <HTTPClient.h>
#else
  #error "Placa nao suportada: use uma ESP32 ou ESP8266."
#endif

#include "config.h"

#if defined(__has_include)
  #if !__has_include("secrets.h")
    #error "Falta o secrets.h: copie secrets.example.h para secrets.h e preencha o Wi-Fi."
  #endif
#endif
#include "secrets.h"

unsigned long ultimoCiclo = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("=== Termometro Wi-Fi -> API HTTP ===");
  Serial.printf("Dispositivo: %s | Sensor: %s\n", DEVICE_ID, SENSOR_NAME);
  Serial.printf("Destino: %s\n", SERVER_URL);

  iniciarSensor();
  conectarWiFi();

  ultimoCiclo = millis() - INTERVALO_ENVIO_MS;  // o primeiro ciclo roda logo no inicio
}

void loop() {
  acompanharWiFi();

  if (millis() - ultimoCiclo < INTERVALO_ENVIO_MS) return;
  ultimoCiclo = millis();

  executarCiclo();
}

// Um ciclo: le o sensor e, se houver Wi-Fi, envia a leitura.
void executarCiclo() {
  float temp, hum;
  if (!lerSensor(temp, hum)) {
    Serial.println("Erro na leitura do sensor.");
    return;
  }

  Serial.printf("Temperatura: %.1f C | Umidade: %.1f %%RH", temp, hum);

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf(" | Wi-Fi: %d dBm\n", WiFi.RSSI());
    enviarLeitura(temp, hum);
  } else {
    Serial.println();
    Serial.println("Sem Wi-Fi: leitura nao enviada.");
  }
  Serial.println("------------------------------");
}