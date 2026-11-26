// Envio da leitura para a API (HTTP POST com JSON).

void montarJson(char* destino, size_t tamanho, float temp, float hum) {
  snprintf(destino, tamanho,
           "{\"deviceId\":\"%s\",\"temperature\":%.1f,\"humidity\":%.1f}",
           DEVICE_ID, temp, hum);
}

// Devolve true se a API respondeu com sucesso (2xx; a API devolve 201).
bool enviarLeitura(float temp, float hum) {
  char json[128];
  montarJson(json, sizeof(json), temp, hum);

  WiFiClient client;
  HTTPClient http;

  if (!http.begin(client, SERVER_URL)) {
    Serial.println("SERVER_URL invalida em config.h.");
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  http.setTimeout(TIMEOUT_HTTP_MS);

  const int codigo = http.POST(json);
  const bool sucesso = (codigo >= 200 && codigo < 300);

  if (codigo > 0) {
    Serial.printf("Enviado %s -> HTTP %d\n", json, codigo);
    if (!sucesso) Serial.println(http.getString());  // mostra o motivo da recusa
  } else {
    Serial.printf("Falha no envio (%d): %s\n", codigo, http.errorToString(codigo).c_str());
  }

  http.end();
  return sucesso;
}
