#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>

TaskHandle_t myFunctionTask;

Servo servo1;
Servo servo2;
Servo servo3;

const int servoPin1 = 13;
const int servoPin2 = 12;
const int servoPin3 = 14;

const char* ssid     = "Nexus Technologies";
const char* password = "nxs@1234";

const char* serverName = "http://192.168.29.50:5000/check";

unsigned long lastTime = 0;
unsigned long timerDelay = 1000;

bool flag1 = 0, flag2 = 0, flag3 = 0, flag4 = 0, flag5 = 0, flag6 = 0, flag7 = 0;

int pos1 = 0;
int pos2 = 0;
int pos3 = 0;

const int trig = 19;
const int echo = 18;
int relay = 23;

int distance = 0;
long duration = 0;

void myFunction(void* pvParameters) {
  for (;;) {
    digitalWrite(trig, HIGH);
    delayMicroseconds(2);
    digitalWrite(trig, LOW);
    delayMicroseconds(10);
    duration = pulseIn(echo, HIGH);
    distance = duration * 0.034 / 2;
    Serial.println(distance);
    delay(1000);
    if (distance <= 10 && flag1 == 0) {
      flag1 = 1;
      flag2 = 1;
    }
    if (distance > 10 && flag1 == 1) {
      flag1 = 0;
      flag2 = 0;
    }

  }
}

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("CONNECTING.....");
  }
  Serial.println("CONNECTED");
}

void send_data(String A) {
  if ((millis() - lastTime) > timerDelay) {
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClient client;
      HTTPClient http;
      http.begin(client, serverName);
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");
      String httpRequestData = String(A);
      int httpResponseCode = http.POST(httpRequestData);
      Serial.println(httpResponseCode);
      if (httpResponseCode > 0) {
        String payload = http.getString();
        Serial.println(payload);
        if (payload == "SCANNED") {
          flag2 = 0;
          flag3 = 1;
          flag4 = 1;
          Serial.println("Success");
        }
        if (payload == "CHARGED") {
          Serial.println("Charging Completed");
          flag5 = 1;
        }
        else {
          Serial.println("ok");
        }
      }
      http.end();
    }
    else {
      Serial.println("WiFi Disconnected");
    }
    lastTime = millis();
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(relay, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  digitalWrite(relay, LOW);
  servo1.attach(13);
  servo2.attach(12);
  servo3.attach(14);


  setup_wifi();

  servo1.write(150);
  servo2.write(0);
  delay(1000);
  servo3.write(180);
  delay(1000);

  xTaskCreatePinnedToCore(myFunction, "myFunctionTask", 1000, NULL, 1, &myFunctionTask, 1);
}

void loop() {
  if (flag2 == 1) {
    send_data("A");
    delay(3000);
  }
  if (flag3 == 1) {
    flag3 = 0;
    Serial.println("Moving Robotic arm for charging");
    delay(1000);
    servo1.write(0);
    delay(1000);
    servo3.write(0);
    delay(1000);
    servo2.write(90);
    delay(1000);
    digitalWrite(relay, HIGH);
  }
  if (flag4 == 1) {
    send_data("B");
    delay(1000);
  }
  if (flag5 == 1) {
    flag5 = 0;
    flag4 = 0;
    digitalWrite(relay, LOW);
    Serial.println("Robotic arm unplugged");
    delay(1000);
    servo2.write(0);
    delay(1000);
    servo3.write(180);
    delay(1000);
    servo1.write(150);
    delay(1000);
  }
}
