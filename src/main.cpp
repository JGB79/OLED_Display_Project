// First OLED test: text + a bouncing ball
// Wiring (OLED -> ESP32-H2):
//   VCC -> 3V3
//   GND -> GND
//   SDA -> GPIO12
//   SCL -> GPIO22

#include <Arduino.h>
#include <Wire.h>              // I2C (built into the ESP32 core)
#include <Adafruit_GFX.h>      // drawing: text, lines, circles...
#include <Adafruit_SSD1306.h>  // talks to the SSD1306 chip on the OLED

#define SDA_PIN 12
#define SCL_PIN 22
#define SCREEN_W 128
#define SCREEN_H 64
#define OLED_ADDR 0x3C  // most of these boards; try 0x3D if it stays blank

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);  // -1 = no reset pin

int ballX = 20, ballY = 30;
int dx = 2, dy = 1;
const int R = 4;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found - check wiring/address");
    while (true) delay(1000);
  }

  // Splash text
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 10);
  display.println("Hello!");
  display.setTextSize(1);
  display.setCursor(10, 40);
  display.println("ESP32-H2 + OLED");
  display.display();  // nothing shows until you call this
  delay(2000);
}

void loop() {
  // Move the ball and bounce off the edges
  ballX += dx;
  ballY += dy;
  if (ballX <= R || ballX >= SCREEN_W - 1 - R) dx = -dx;
  if (ballY <= 10 + R || ballY >= SCREEN_H - 1 - R) dy = -dy;

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("uptime: ");
  display.print(millis() / 1000);
  display.print("s");
  display.drawFastHLine(0, 9, SCREEN_W, SSD1306_WHITE);
  display.fillCircle(ballX, ballY, R, SSD1306_WHITE);
  display.display();

  delay(16);  // ~60 fps
}
