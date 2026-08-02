#include <ESP8266WiFi.h>

const char* ssid = "Amoor";
const char* password = "123456789";

// ThingsBoard server
const char* server = "eu.thingsboard.cloud";
String token = "bfSAynogpJQyfJkXOpZt";

WiFiClient client;

String data = "";

void setup() {
  Serial.begin(9600);

  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      Serial.println("Received: " + data);
      processData(data);
      data = "";
    } else {
      data += c;

      // Prevent overflow / garbage frames
      if (data.length() > 120) {
        data = "";
      }
    }
  }
}

void processData(String d) {

  float temp = 0, wire = 0, lat = 0, lon = 0;

  int parsed = sscanf(d.c_str(),
                      "T:%f,W:%f,LAT:%f,LON:%f",
                      &temp, &wire, &lat, &lon);

  // Accept at least temperature + wire
  if (parsed < 2 || d.indexOf("T:") == -1) {
    Serial.println("Invalid data, skipping...");
    return;
  }

  Serial.println("Parsed OK");
  Serial.print("Temp: "); Serial.println(temp);
  Serial.print("Wire: "); Serial.println(wire);

  // JSON payload for ThingsBoard
  String payload = "{";
  payload += "\"temperature\":" + String(temp) + ",";
  payload += "\"wire_length\":" + String(wire);

  if (parsed >= 4) {
    payload += ",\"latitude\":" + String(lat, 6);
    payload += ",\"longitude\":" + String(lon, 6);
  }

  payload += "}";

  Serial.println("Payload: " + payload);

  // Connect to server
  Serial.println("Connecting to ThingsBoard...");

  if (client.connect(server, 80)) {

    String url = "/api/v1/" + token + "/telemetry";

    client.print(String("POST ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Content-Type: application/json\r\n" +
                 "Content-Length: " + payload.length() + "\r\n\r\n" +
                 payload);

    Serial.println("HTTP request sent");

    // RESPONSE HANDLING
    unsigned long timeout = millis() + 3000;

    while (client.available() || millis() < timeout) {
      if (client.available()) {
        String line = client.readStringUntil('\n');
        Serial.println(line);
      }
    }

  } else {
    Serial.println("Connection failed!");
  }

  client.stop();

  // delay for ThingsBoard 
  delay(10000);
}