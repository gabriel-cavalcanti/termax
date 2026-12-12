// Envio da leitura para a API (HTTP POST com JSON).
// A URL em config.h pode ser http:// (rede local) ou https:// (ex.: tunel do VS Code).

void montarJson(char* destino, size_t tamanho, float temp, float hum) {
  snprintf(destino, tamanho,
           "{\"deviceId\":\"%s\",\"temperature\":%.1f,\"humidity\":%.1f}",
           DEVICE_ID, temp, hum);
}

bool usaHttps() {
  return strncmp(SERVER_URL, "https://", 8) == 0;
}

// Faz o POST com o cliente recebido (comum ou seguro).
// Devolve true se a API respondeu com sucesso (2xx; a API devolve 201).
bool postarJson(WiFiClient &client, const char* json) {
  HTTPClient http;

  if (!http.begin(client, SERVER_URL)) {
    Serial.println("SERVER_URL invalida em config.h.");
    return false;
  }

  http.addHeader("Content-Type", "application/json");
  if (strstr(SERVER_URL, ".devtunnels.ms") != nullptr) {
    http.addHeader("X-Tunnel-Skip-AntiPhishing-Page", "true");  // pula o aviso da Microsoft
  }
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

bool enviarLeitura(float temp, float hum) {
  char json[128];
  montarJson(json, sizeof(json), temp, hum);

  if (usaHttps()) {
    WiFiClientSecure client;
    client.setInsecure();  // NAO valida o certificado: ok para estudo, nao para producao
    return postarJson(client, json);
  }

  WiFiClient client;
  return postarJson(client, json);
}