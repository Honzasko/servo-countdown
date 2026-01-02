#include "servo/SG90.hpp"
#include <hardware/gpio.h>
#include <pico/time.h>
#include "GPIO.hpp"
#include "TM1637.hpp" 

#define PWM 0
#define CLK 4
#define DIO 3

SG90 servo(PWM);
GPIO ledON(1,GPIO_OUT);
GPIO ledOFF(2,GPIO_OUT);
TM1637 timeDisplay(CLK,DIO);    

struct repeating_timer time;

bool checkStatus(struct repeating_timer *t){
    if(servo.isMoving()) {
        ledON.high();
        ledOFF.low();
    }
    else {
        ledON.low();
        ledOFF.high();
    }
    return true;  
}

void wait(){
    for(int i = 0;i <= 5;i++){
        sleep_ms(1000);
        timeDisplay.setDigits(0, 0, 0, 5-i);
    }
}

void setup(){
    GPIO onboard(25,GPIO_OUT);
    onboard.high();
    add_repeating_timer_ms(10, checkStatus, NULL, &time);
}


void loop(){
    servo.setPos(0);
    wait();
    servo.setPos(180);
    wait();
}

int main(){
    setup();
    while(true) loop(); 
    return 0;
}