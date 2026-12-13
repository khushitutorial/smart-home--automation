#include <WiFi.h>
#include <WebServer.h>

const int LED1 = 26;  // diagram.json mein apne pins check karo
const int LED2 = 27;
WebServer server(80);

void toggle(int pin) {
  digitalWrite(pin, !digitalRead(pin));
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);

  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.localIP());

  server.on("/", []() {
    server.send(200, "text/html",
      "<h1>ESP32 Server</h1>"
      "<a href='/led1'>Toggle LED1</a><br>"
      "<a href='/led2'>Toggle LED2</a>");
  });
  server.on("/led1", []() { toggle(LED1); });
  server.on("/led2", []() { toggle(LED2); });
  server.begin();
}

void loop() {
  server.handleClient();
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '1') digitalWrite(LED1, !digitalRead(LED1));
    if (c == '2') digitalWrite(LED2, !digitalRead(LED2));
  }
}
