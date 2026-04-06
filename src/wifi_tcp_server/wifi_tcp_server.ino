#include <WiFi.h>
#include "secrets.h"

// ── 설정 ────────────────────────────────────────────────
#define TCP_PORT        8080
#define MAX_CLIENTS     4
#define BROADCAST_MS    5000   // 브로드캐스트 주기 (ms)
#define LED_PIN         LED_BUILTIN

// ── 전역 ────────────────────────────────────────────────
WiFiServer server(TCP_PORT);
WiFiClient clients[MAX_CLIENTS];

unsigned long lastBroadcast = 0;

// ── 함수 선언 ────────────────────────────────────────────
void connectWiFi();
void acceptNewClients();
void handleClients();
void broadcastRandom();
void handleCommand(const String& cmd);

// ────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  connectWiFi();

  server.begin();
  Serial.printf("[Server] TCP 서버 시작 - IP: %s  Port: %d\n",
                WiFi.localIP().toString().c_str(), TCP_PORT);
}

void loop() {
  acceptNewClients();
  handleClients();

  if (millis() - lastBroadcast >= BROADCAST_MS) {
    lastBroadcast = millis();
    broadcastRandom();
  }
}

// ── WiFi 연결 ────────────────────────────────────────────
void connectWiFi() {
  Serial.printf("[WiFi] SSID: %s 에 연결 중...\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.printf("\n[WiFi] 연결됨  IP: %s\n", WiFi.localIP().toString().c_str());
}

// ── 신규 클라이언트 수락 ─────────────────────────────────
void acceptNewClients() {
  if (!server.hasClient()) return;

  WiFiClient newClient = server.accept();
  if (!newClient) return;

  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (!clients[i] || !clients[i].connected()) {
      clients[i] = newClient;
      Serial.printf("[Client] #%d 접속: %s\n", i,
                    newClient.remoteIP().toString().c_str());
      newClient.println("CONNECTED");
      return;
    }
  }

  // 슬롯이 가득 찬 경우
  newClient.println("ERROR:SERVER_FULL");
  newClient.stop();
  Serial.println("[Client] 최대 접속 수 초과 - 연결 거부");
}

// ── 클라이언트 데이터 처리 ───────────────────────────────
void handleClients() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (!clients[i] || !clients[i].connected()) continue;

    while (clients[i].available()) {
      String cmd = clients[i].readStringUntil('\n');
      cmd.trim();
      if (cmd.length() == 0) continue;

      Serial.printf("[Client #%d] 수신: %s\n", i, cmd.c_str());
      handleCommand(cmd);

      // 명령 수신 확인 응답
      clients[i].printf("ACK:%s\n", cmd.c_str());
    }
  }
}

// ── LED 명령 처리 ─────────────────────────────────────────
void handleCommand(const String& cmd) {
  if (cmd == "LED_ON") {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[LED] ON");
  } else if (cmd == "LED_OFF") {
    digitalWrite(LED_PIN, LOW);
    Serial.println("[LED] OFF");
  } else {
    Serial.printf("[CMD] 알 수 없는 명령: %s\n", cmd.c_str());
  }
}

// ── 5초 주기 브로드캐스트 ────────────────────────────────
void broadcastRandom() {
  int value = random(1, 10000);
  String msg = "SENSOR:" + String(value) + "\n";

  int count = 0;
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i] && clients[i].connected()) {
      clients[i].print(msg);
      count++;
    }
  }

  if (count > 0) {
    Serial.printf("[Broadcast] %s -> %d 클라이언트\n", msg.c_str(), count);
  }
}
