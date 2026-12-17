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
#include <fonts/Org_01.h>
#include <ball.h>

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);  // -1 = no reset pin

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
  
  display.clearDisplay();
  display.setFont(&Org_01);
  display.setTextSize(1);
  display.setCursor(0, 6);
  display.print("uptime: ");
  display.print(millis() / 1000);
  display.print("s");
  display.drawFastHLine(0, 9, SCREEN_W, SSD1306_WHITE);
  if(ball_collision()) display.invertDisplay(true);
  else display.invertDisplay(false);
  ball_machine(&display);
  for(int i = 0; i < 3; i++){
    trail(3, &display, i);
    trail(7, &display, i);
    trail(11, &display, i);
  }
  display.display();

  delay(16);  // ~60 fps
}
