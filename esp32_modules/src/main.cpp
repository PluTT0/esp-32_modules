#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

// ST7789 Display Pins (Hardware SPI)
#define TFT_CS 1
#define TFT_RST 4
#define TFT_DC 3
#define TFT_MOSI 7
#define TFT_SCLK 10

// Initialize Display
Adafruit_ST7789 tft =
    Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// Initialize Sensors
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp; // I2C

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("AHT20 + BMP280 Test");

  // I2C Pins: SDA = 5, SCL = 6 (Default for Adafruit QT Py ESP32-C3)
  Wire.begin(5, 6);

  // Initialize Display
  tft.init(240, 240);
  tft.setRotation(3);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(0, 0);
  tft.println("Initializing...");

  // Initialize AHT20
  if (!aht.begin()) {
    Serial.println("Could not find AHT? Check wiring");
    tft.setTextColor(ST77XX_RED);
    tft.println("AHT error!");
    while (1)
      delay(10);
  }
  Serial.println("AHT10 or AHT20 found");

  // Initialize BMP280
  // 0x77 is the default address. If it fails, try 0x76.
  if (!bmp.begin(0x77)) {
    if (!bmp.begin(0x76)) {
      Serial.println("Could not find a valid BMP280 sensor, check wiring!");
      tft.setTextColor(ST77XX_RED);
      tft.println("BMP error!");
      while (1)
        delay(10);
    }
  }
  Serial.println("BMP280 found");

  // BMP280 default settings
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */

  tft.fillScreen(ST77XX_BLACK);
}

void loop() {
  // Read AHT20
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity,
               &temp); // populate temp and humidity objects with fresh data

  // Read BMP280
  float pressure = bmp.readPressure(); // Pascals
  float bmp_temp = bmp.readTemperature();

  Serial.print("Temp: ");
  Serial.print(temp.temperature);
  Serial.println(" C");
  Serial.print("Hum: ");
  Serial.print(humidity.relative_humidity);
  Serial.println(" %");
  Serial.print("Pres: ");
  Serial.print(pressure);
  Serial.println(" Pa");

  // Display Data
  tft.fillScreen(ST77XX_BLACK); // Clear screen (or partial update for speed)

  int pad_x = 10;
  int pad_y = 10;

  tft.setCursor(pad_x, pad_y);
  tft.setTextColor(ST77XX_CYAN);
  tft.setTextSize(2);
  tft.println("AHT20+BMP280");

  // Spacer
  tft.setCursor(pad_x, tft.getCursorY() + 10);

  // Temperature (Average or just AHT)
  tft.setTextColor(ST77XX_YELLOW);
  tft.print("Tmp: ");
  tft.print(temp.temperature, 1);
  tft.println(" C");
  tft.setCursor(pad_x, tft.getCursorY());

  // Humidity
  tft.setTextColor(ST77XX_BLUE);
  tft.print("Hum: ");
  tft.print(humidity.relative_humidity, 1);
  tft.println(" %");
  tft.setCursor(pad_x, tft.getCursorY());

  // Pressure
  tft.setTextColor(ST77XX_GREEN);
  tft.print("Prs: ");
  tft.print(pressure / 100.0F, 1); // hPa
  tft.println(" hPa");

  delay(2000);
}