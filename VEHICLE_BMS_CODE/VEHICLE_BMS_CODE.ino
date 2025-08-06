#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128  // OLED display width
#define SCREEN_HEIGHT 64  // OLED display height

#define OLED_RESET    -1  // Reset pin (not used)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


const char* ssid     = "Nexus Technologies";
const char* password = "nxs@1234";

const char* serverName =  "http://192.168.29.50:5000/test";

unsigned long lastTime = 0;
unsigned long timerDelay = 1000;
int count = 0;
float voltage;
int bat_percentage;
int analogInPin  = 34;    // Analog input pin
int sensorValue;
float calibration = 0.20; // Calibration value for accurate measurement
bool flag=0;

void setup_wifi()
{
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println("CONNECTING.....");
  }
  Serial.println("CONNECTED");
}

void send_data(String A)
{
  if ((millis() - lastTime) > timerDelay)
  {
    if (WiFi.status() == WL_CONNECTED)
    {
      WiFiClient client;
      HTTPClient http;
      http.begin(client, serverName);
      http.addHeader("Content-Type", "application/x-www-form-urlencoded");
      String httpRequestData = String(A);
      int httpResponseCode = http.POST(httpRequestData);
      Serial.println(httpResponseCode);
      if (httpResponseCode > 0)
      {
        String res = http.getString();
        Serial.println(res);
      }
      http.end();
    }
    else
    {
      Serial.println("WiFi Disconnected");
    }
    lastTime = millis();
  }
}

void setup()
{
  Serial.begin(9600);
  setup_wifi();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Stop execution if OLED not found
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
}

void loop()
{

  sensorValue = analogRead(analogInPin);
  voltage = (((sensorValue * 3.3) / 4095) * 2 + calibration); // Adjust for voltage divider
  if (voltage < 0.30) {
    voltage = 0;
  }

  bat_percentage = mapfloat(voltage, 0 , 3.7, 0, 100);

  if (bat_percentage >= 100) {
    bat_percentage = 100;
  }
  if (bat_percentage <= 0) {
    bat_percentage = 0;
  }

  // Print values in Serial Monitor
  Serial.print("Output Voltage = ");
  Serial.println(voltage);
  Serial.print("Battery Percentage = ");
  Serial.println(bat_percentage);

  // Display on OLED
  display.clearDisplay();
  display.setCursor(10, 10);
  display.print("Voltage: ");
  display.print(voltage);
  display.print("V");

  display.setCursor(10, 30);
  display.print("Battery: ");
  display.print(bat_percentage);
  display.print("%");

  display.display(); // Refresh OLED display

  delay(300);

  if (bat_percentage == 100 && flag==0)
  {
    flag=1;
    Serial.println("battery full");
    send_data("A");
    
  }
  if (bat_percentage <= 90)
  {
    flag=0;
  }
}

// Function to map float values
float mapfloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
