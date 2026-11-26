// Leitura do sensor. O sensor e escolhido em config.h.
// Todas as opcoes oferecem a mesma interface:
//   iniciarSensor()            prepara o sensor (uma vez, no setup)
//   lerSensor(temp, hum)       devolve true se a leitura e valida

#if defined(SENSOR_DHT22)

#include <DHT.h>

DHT dht(PIN_DHT, DHT22);

void iniciarSensor() {
  dht.begin();
}

bool lerSensor(float &temp, float &hum) {
  temp = dht.readTemperature();
  hum  = dht.readHumidity();
  return !(isnan(temp) || isnan(hum));
}

#elif defined(SENSOR_AHT20)

#include <Wire.h>
#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 aht;
bool ahtPronto = false;

void iniciarSensor() {
#ifdef PIN_SDA
  Wire.begin(PIN_SDA, PIN_SCL);
#else
  Wire.begin();  // pinos I2C padrao da placa (ESP8266: SDA = D2, SCL = D1)
#endif

  ahtPronto = aht.begin(&Wire);
  if (!ahtPronto) {
    Serial.println("AHT20 nao encontrado. Confira SDA, SCL e a alimentacao (3V3).");
  }
}

bool lerSensor(float &temp, float &hum) {
  if (!ahtPronto) {  // tenta de novo se nao foi encontrado no boot
    ahtPronto = aht.begin(&Wire);
    if (!ahtPronto) return false;
  }

  sensors_event_t eventoUmidade, eventoTemp;
  if (!aht.getEvent(&eventoUmidade, &eventoTemp)) return false;

  temp = eventoTemp.temperature;
  hum  = eventoUmidade.relative_humidity;
  return !(isnan(temp) || isnan(hum));
}

#else  // SENSOR_SIMULADO

float tempSimulada = 22.0f;
float umidSimulada = 55.0f;

void iniciarSensor() {
  randomSeed(micros());
  Serial.println("Sensor SIMULADO: os valores sao de teste, nao sao medicoes.");
}

bool lerSensor(float &temp, float &hum) {
  // Varia um pouco a cada leitura para o grafico do dashboard ficar vivo.
  tempSimulada += random(-5, 6) / 10.0f;
  umidSimulada += random(-10, 11) / 10.0f;
  tempSimulada = constrain(tempSimulada, 15.0f, 30.0f);
  umidSimulada = constrain(umidSimulada, 40.0f, 70.0f);

  temp = tempSimulada;
  hum  = umidSimulada;
  return true;
}

#endif
