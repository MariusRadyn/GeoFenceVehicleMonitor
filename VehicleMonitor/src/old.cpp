// #include <Arduino.h>
// #include <ESP8266WiFi.h>

// String myName = "ESP12F";
// String command = "";
// const char* ssid = "VoxFibre#59923";
// const char* password = "8JudJNS2";
// const char* server = "192.168.1.108";  // <-- replace with your Pi's IP
// const int port = 8080;
// WiFiClient client;

// // put function declarations here:
// String getHttpPacketS(String);

// const int ledPin    = 2; // Built-in LED
// const int buttonPin = 0; // GPIO0 button

// unsigned long previousLED = 0;
// const long ledInterval = 500; // 500ms blink

// unsigned long previousSend = 0;
// const long sendInterval = 5000; // 5 seconds between data sends

// // Helper function to build HTTP GET request
// String getHttpPacket(const String &url) {
//   return String("GET ") + url + " HTTP/1.1\r\n" +
//          "Host: " + server + "\r\n" +
//          "Connection: close\r\n\r\n";
// }

// void xsetup() {
//   pinMode(ledPin, OUTPUT);
//   pinMode(buttonPin, INPUT_PULLUP); // Use internal pull-up

//   Serial.begin(9600);
//   WiFi.begin(ssid, password);
//   Serial.println("\nConnecting to WiFi...");
//   Serial.println("1. WiFi Stat: " + String(WiFi.status()) );
   
// }

// void xloop() {
//   // Non-blocking Wi-Fi connection check
//   if (WiFi.status() != WL_CONNECTED) {
//     Serial.println("WiFi Stat: " + String(WiFi.status()) );
//     Serial.println("\nMAC: " + WiFi.macAddress());
//     Serial.println("\nReconnecting to WiFi...");
//     WiFi.reconnect();
//     delay(500); // short wait, non-blocking
//     return;    // skip rest of loop until connected
//   }

//   // Non-blocking LED blink
//   unsigned long currentMillis = millis();
//   if (currentMillis - previousLED >= ledInterval) {
//     previousLED = currentMillis;
//     digitalWrite(ledPin, !digitalRead(ledPin)); // toggle LED
//   }

//   // Send data periodically
//   if (currentMillis - previousSend >= sendInterval) {
//     previousSend = currentMillis;

//     if (client.connect(server, port)) {
//       // Random test data
//       String command = "/data?value=" + String(random(0, 100));
//       client.print(getHttpPacket(command));
//       Serial.println("Sent: " + command);

//       // Check button
//       if (digitalRead(buttonPin) == LOW) {
//         delay(50); // simple debounce
//         String btnCmd = "/MON/" + myName + "/BUTTON0";
//         client.print(getHttpPacket(btnCmd));
//         Serial.println("Button pressed, sent: " + btnCmd);
//       }

//       // Read server response (optional)
//       while (client.connected() && !client.available()) delay(10);
//       while (client.available()) {
//         String line = client.readStringUntil('\n');
//         Serial.println(line);
//       }
//       client.stop();
//     } else {
//       Serial.println("Connection to server failed");
//     }
//   }
// }
