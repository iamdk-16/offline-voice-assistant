#include <Adafruit_NeoPixel.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ESP32Servo.h>
#include <HardwareSerial.h>
#include <DHT.h>

// OLED display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// NeoPixel settings
#define PIN        23
#define NUMPIXELS  1
Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// Servo settings
Servo curtainServo;

// DHT11 settings
#define DHTPIN 25
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// VC-02 UART settings
// GPIO 32 = RX (receives data FROM VC-02 TX)
// GPIO 26 = TX (sends data TO VC-02 RX)
HardwareSerial VC02Serial(2);

// Helper: show short text at size 2 (fits ~10 chars per line)
void showBigText(String line1, String line2 = "") {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 10);
  display.println(line1);
  if (line2 != "") {
    display.setCursor(0, 35);
    display.println(line2);
  }
  display.display();
}

// Helper: show long text at size 1 (fits ~21 chars per line)
void showSmallText(String line1, String line2 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 20);
  display.println(line1);
  if (line2 != "") {
    display.setCursor(0, 35);
    display.println(line2);
  }
  display.display();
}

void setup()
{
  Serial.begin(115200);

  // Initialize VC-02 serial on GPIO 32 (RX) and 26 (TX)
  VC02Serial.begin(9600, SERIAL_8N1, 32, 26);

  // Output pins
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);
  pinMode(17, OUTPUT);
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);

  // NeoPixel setup
  pinMode(PIN, OUTPUT);
  strip.begin();
  strip.setBrightness(100);
  strip.show();

  // OLED setup
  display.begin(0x3C, true);
  display.clearDisplay();
  display.display();

  // Servo setup
  curtainServo.attach(4);
  curtainServo.write(0);

  // DHT11 setup
  dht.begin();

  // Show welcome on startup
  showBigText("Pudding", "Ready!");
  Serial.println("Smart Home Ready!");
}

void loop()
{
  if (VC02Serial.available() > 0) {
    byte incomingByte = VC02Serial.read();

    Serial.print("Received: 0x");
    Serial.println(incomingByte, HEX);

    // Lights ON - "Turn on lights"
    if (incomingByte == 0x1E) {
      strip.setPixelColor(0, strip.Color(255, 255, 255));
      strip.show();
      showBigText("Lights", "ON");
    }

    // Lights OFF - "Turn off lights"
    if (incomingByte == 0x2D) {
      strip.setPixelColor(0, 0);
      strip.show();
      showBigText("Lights", "OFF");
    }

    // Fan ON - "Turn on fan"
    if (incomingByte == 0x3B) {
      digitalWrite(13, HIGH);
      showBigText("Fan", "ON");
    }

    // Fan OFF - "Turn off fan"
    if (incomingByte == 0x4C) {
      digitalWrite(13, LOW);
      showBigText("Fan", "OFF");
    }

    // Curtains OPEN - "Open curtains"
    if (incomingByte == 0x5A) {
      curtainServo.write(90);
      showBigText("Curtains", "OPEN");
    }

    // Curtains CLOSED - "Close curtains"
    if (incomingByte == 0x6F) {
      curtainServo.write(0);
      showBigText("Curtains", "CLOSED");
    }

    // Show TEMPERATURE - "Show temperature"
    if (incomingByte == 0x7C) {
      float temp = dht.readTemperature();
      if (isnan(temp)) {
        showSmallText("Sensor Error!");
      } else {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SH110X_WHITE);
        display.setCursor(0, 10);
        display.println("Temperature:");
        display.setTextSize(2);
        display.setCursor(0, 30);
        display.print(temp, 1);
        display.println(" C");
        display.display();
      }
    }

    // Show HUMIDITY - "Show humidity"
    if (incomingByte == 0xF0) {
      float hum = dht.readHumidity();
      if (isnan(hum)) {
        showSmallText("Sensor Error!");
      } else {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SH110X_WHITE);
        display.setCursor(0, 10);
        display.println("Humidity:");
        display.setTextSize(2);
        display.setCursor(0, 30);
        display.print(hum, 1);
        display.println(" %");
        display.display();
      }
    }

    // Welcome - "Welcome master"
    if (incomingByte == 0xA5) {
      showBigText("WELCOME", "MASTER!");
    }

    // Goodbye - "Take care"
    if (incomingByte == 0xD3) {
      showBigText("TAKE", "CARE!");
    }
  }
}
