#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "tsa";
const char* password = "12345678";

#define REF_NR 2  // aici modifici pentru fiecare refilatrice

#define BUTTON_PIN D5

const char* serverUrl = "http://192.168.66.239/refilatrice/refi.php";

int lastState = HIGH;
unsigned long lastPress = 0;
const unsigned long debounceDelay = 400;  // 150ms — perfect pentru butoane mecanice

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  int state = digitalRead(BUTTON_PIN);

  // detectăm apăsarea + protecție debounce
  if (state == LOW && lastState == HIGH && (millis() - lastPress > debounceDelay)) {

    lastPress = millis(); // salvăm momentul când s-a apăsat
    Serial.println("Buton apasat!");

    if (WiFi.status() == WL_CONNECTED) {
      WiFiClient client;
      HTTPClient http;

      http.begin(client, serverUrl);
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");

      String postData = "ref=" + String(REF_NR) + "&act=refilat";

      int httpCode = http.POST(postData);

      if (httpCode > 0) {
        Serial.println("Raspuns server: " + http.getString());
      } else {
        Serial.println("Eroare la trimitere!");
      }

      http.end();
    }
  }

  lastState = state;
}
