#include <ball.h>
#include <Arduino.h>
#include <Wire.h>              // I2C (built into the ESP32 core)
#include <Adafruit_GFX.h>      // drawing: text, lines, circles...
#include <Adafruit_SSD1306.h>  // talks to the SSD1306 chip on the OLED
#include <fonts/Org_01.h>

int trailX, trailY;
int records[3][HISTORY_SIZE][2]; //Circular buffer to save previous x and y position of balls
int records_index = 0;
const int R = 3; //Radius
const int Rtrail = 1; //Trail Balls Radius

Ball Balls[NUM_OF_BALLS] = {
    {20,30,2,1},
    {30,20,1,-2},
    {50,50,2,3}
};

void ring_buffer_index( ){
    if (records_index >= HISTORY_SIZE-1)
        records_index = 0;
    else
        records_index++;
}

int previous_index(int delay){
    int index = 0;
    index = records_index - delay;
    if (index < 0)
        index = HISTORY_SIZE + index--; //loop index back if negative
    return index;
}

bool ball_collision(){
    bool collision = false;

    for(int i = 0; i < NUM_OF_BALLS; i++){
        for (int j = i + 1; j < NUM_OF_BALLS; j++){// Claude says square roots are sluggish and Quake would agree with that
            int distance_x = abs(Balls[i].position_x - Balls[j].position_x);
            int distance_y = abs(Balls[i].position_y - Balls[j].position_y);
            int dot = (Balls[i].dx - Balls[j].dx)*(Balls[j].position_x - Balls[i].position_x)+
                      (Balls[i].dy - Balls[j].dy)*(Balls[j].position_y - Balls[i].position_y);
            if(pow(R*R,2) >= pow(distance_x, 2)+ pow(distance_y,2) && dot > 0) {
                int temp_dx= Balls[i].dx;
                Balls[i].dx = Balls[j].dx;
                Balls[j].dx = temp_dx;
                int temp_dy= Balls[i].dy;
                Balls[i].dy = Balls[j].dy;
                Balls[j].dy = temp_dy;
                collision = true;
            }
        }

    }
    if(collision == 1)
        return true;
    else
        return false;
}

void ball_engine(Adafruit_SSD1306* display_ptr){//Handles ball position and direction logic
    
    bool collision = ball_collision();
    for(int i = 0; i < NUM_OF_BALLS; i++){
        //Checks if the ball has collided with the wall or another ball
        //Pushes ball back into screen in case it leaves and stays trap in an edge
        if (Balls[i].position_x <= R){
            Balls[i].dx = abs(Balls[i].dx);
            Balls[i].position_x = R+1;
        }
        if (Balls[i].position_x >= SCREEN_W - 1 - R){
            Balls[i].dx = -abs(Balls[i].dx);
            Balls[i].position_x = SCREEN_W - 1 - R;
        }
        if (Balls[i].position_y <= 10 + R){
            Balls[i].dy = abs(Balls[i].dy);
            Balls[i].position_y = 10 + R+1;
        }
        if (Balls[i].position_y >= SCREEN_H - 1 - R){
            Balls[i].dy = -abs(Balls[i].dy);
            Balls[i].position_y = SCREEN_H - 1 - R;
        }

        //Updates Ball Position
        records[i][records_index][0] = Balls[i].position_x;
        records[i][records_index][1] = Balls[i].position_y;
        Balls[i].position_x += Balls[i].dx;
        Balls[i].position_y += Balls[i].dy;
    }
    ring_buffer_index();

    for(int i = 0; i < NUM_OF_BALLS; i++){
        display_ptr->fillCircle(Balls[i].position_x, Balls[i].position_y, R, SSD1306_WHITE);
    }

}

void trail(int number, Adafruit_SSD1306* display_ptr, int ball){
    trailX = records[ball][previous_index(number)][0]; //X location of trail based on previous location of main ball
    trailY = records[ball][previous_index(number)][1]; //Y location of trail based on previous location of main ball
    display_ptr->fillCircle(trailX, trailY, Rtrail, SSD1306_WHITE);
}