// Conexao Wi-Fi: conecta no boot e acompanha o estado durante o loop.

void conectarWiFi() {
  WiFi.persistent(false);        // nao grava as credenciais na flash a cada boot
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);   // reconecta sozinho se o sinal cair
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Conectando a ");
  Serial.print(WIFI_SSID);

  const unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < TIMEOUT_WIFI_MS) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sem conexao por enquanto. Seguindo e tentando em segundo plano.");
  }
}

void mostrarInfoRede() {
  Serial.printf("  SSID: %s\n", WiFi.SSID().c_str());
  Serial.printf("  IP:   %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("  MAC:  %s\n", WiFi.macAddress().c_str());
  Serial.printf("  RSSI: %d dBm\n", WiFi.RSSI());
}

// Chame no loop(): avisa uma unica vez quando a conexao cai ou volta.
void acompanharWiFi() {
  static bool estavaConectado = false;
  const bool conectado = (WiFi.status() == WL_CONNECTED);

  if (conectado && !estavaConectado) {
    Serial.println("Wi-Fi conectado.");
    mostrarInfoRede();
  } else if (!conectado && estavaConectado) {
    Serial.println("ATENCAO: conexao Wi-Fi perdida! Reconectando...");
  }

  estavaConectado = conectado;
}
