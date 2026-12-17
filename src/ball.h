#pragma
#include <Arduino.h>
#include <Wire.h>              // I2C (built into the ESP32 core)
#include <Adafruit_GFX.h>      // drawing: text, lines, circles...
#include <Adafruit_SSD1306.h>  // talks to the SSD1306 chip on the OLED
#include <fonts/Org_01.h>

#define SDA_PIN 12
#define SCL_PIN 22
#define SCREEN_W 128
#define SCREEN_H 64
#define OLED_ADDR 0x3C  // most of these boards; try 0x3D if it stays blank
#define HISTORY_SIZE 15
#define NUM_OF_BALLS 3

void ring_buffer_index();
int previous_index(int delay);
void ball_machine(Adafruit_SSD1306* display_ptr);
void trail(int number, Adafruit_SSD1306* display_ptr, int ball);
bool ball_collision();

struct Ball { //Postion X, Position Y, Speed X, Speed Y
    int position_x;
    int position_y;
    int dx;
    int dy;
};