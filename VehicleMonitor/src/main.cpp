#include <ESP8266WiFi.h>

const char* ssid = "VoxFibre#59923";
const char* password = "8JudJNS2";
const char* server = "192.168.1.108";  // <-- replace with your Pi's IP
const int port = 8080;

const int ledPin    = 2; // Built-in LED
const int buttonPin = 0; // GPIO0 button

void setup() {
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
  WiFi.begin(ssid, password);
  Serial.println("\nConnecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  WiFiClient client;

  if (client.connect(server, port)) {
    String url = "/data?value=" + String(random(0, 100));
    client.print(String("GET ") + url + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");

    Serial.println("Sent: " + url);
  } else {
    Serial.println("Connection failed");
  }

  delay(5000); // send every 5 seconds
}
