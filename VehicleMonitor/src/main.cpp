#include <WiFi.h>


#define DEBOUNCE_DELAY 200
#define MS_DELAY 10

const char* ssid = "VoxFibre#59923";
const char* password = "8JudJNS2";
const char* server = "192.168.1.108";  // <-- replace with your Pi's IP
const int port = 8080;

int CasePtr = 0;

int lastDebTime = 0;
int last1MsTime = 0;
int last1SecTime = 0;
bool time_1sec_Flag = false;
bool time_1ms_Flag = false;

bool buttonPressed = false;

const int LED1_PIN   = 2; // Built-in LED
const int BUT1_PIN = 0; // GPIO0 button
 
void SendHttpMsg(String msg);
void buttonISR();
void OneSecTimer();
void MiliSecTimer();  

void IRAM_ATTR buttonISR() {
  uint32_t currentTime = millis();
  if (currentTime - lastDebTime > DEBOUNCE_DELAY) {
    lastDebTime = currentTime;
    digitalWrite(LED1_PIN, !digitalRead(LED1_PIN)); // toggle LED
    buttonPressed = true;
  }
}

// Declare task handle
TaskHandle_t BlinkTaskHandle = NULL;

void BlinkTask(void *parameter) {
  for (;;) { // Infinite loop
    digitalWrite(LED1_PIN, HIGH);
    Serial.println("BlinkTask: LED ON");
    vTaskDelay(1000 / portTICK_PERIOD_MS); // 1000ms
    digitalWrite(LED1_PIN, LOW);
    Serial.println("BlinkTask: LED OFF");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    Serial.print("BlinkTask running on core ");
    Serial.println(xPortGetCoreID());
  }
}

void OneSecTimer(){
  uint32_t currentTime = millis();
  if (currentTime - last1SecTime < 1000) return;
  last1SecTime = currentTime;
  time_1sec_Flag = true;
}

void MiliSecTimer(){
  uint32_t currentTime = millis();
  if (currentTime - last1MsTime < 10) return;
  last1MsTime = currentTime;
  time_1ms_Flag = true;
}

void SendHttpMsg(String msg){
  WiFiClient client;

  if (client.connect(server, port)) {
    client.print(String("GET ") + msg + " HTTP/1.1\r\n" +
                 "Host: " + server + "\r\n" +
                 "Connection: close\r\n\r\n");

    Serial.println("Sent: " + msg);
  } else {
    Serial.println("Connection failed");
  }
}

void setup() {
  pinMode(LED1_PIN, OUTPUT);
  digitalWrite(LED1_PIN, HIGH);
  
  attachInterrupt(digitalPinToInterrupt(BUT1_PIN), buttonISR, FALLING);
  Serial.begin(9600);
}

void loop() {
  MiliSecTimer();
  OneSecTimer();

  //1ms
  if(!time_1ms_Flag) return;
  time_1ms_Flag = false;
  
  switch (CasePtr)
  {
    case 0:
    WiFi.begin(ssid, password);
    Serial.println("\nConnecting to WiFi...");
    CasePtr++;  
    break;
  
    case 1: 
     if (WiFi.status() != WL_CONNECTED) {
      if(time_1sec_Flag){
        time_1sec_Flag = false;
        Serial.print(".");
      }
    }
    else{
      Serial.println("\nConnected!");
      Serial.print("IP address: ");
      Serial.println(WiFi.SSID());
      Serial.println(WiFi.localIP());
      CasePtr++;
    }
    break; 

    case 2:
    if(buttonPressed){
      buttonPressed = false;
      SendHttpMsg("Button Pressed");
    }
    break;

    default:
    break;
  }
}

void xsetup() {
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

void xloop() {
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