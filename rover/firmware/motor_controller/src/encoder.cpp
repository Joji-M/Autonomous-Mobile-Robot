#include <Arduino.h>
#include <micro_ros_platformio.h>
#include "encoder.hpp"
#include "hardware_pins.hpp"


static volatile int32_t ticks_FL = 0;
static volatile int32_t ticks_BL = 0;
static volatile int32_t ticks_FR = 0;
static volatile int32_t ticks_BR = 0;


//created a mutex(mutual exclusion lock) for the ESP32.
portMUX_TYPE encoder_mux = portMUX_INITIALIZER_UNLOCKED;

//IRAM_ATTR tells teh compiler, store this function in instruction RAM
//Faster than flash memory. 
static void IRAM_ATTR encoderFLISR()
{
    bool c1 = digitalRead(RoverPins::C1_FL);
    bool c2 = digitalRead(RoverPins::C2_FL);

    portENTER_CRITICAL_ISR(&encoder_mux);
    //ticks_FL++;
    
    if(c1 == c2)
    {
        ticks_FL++;
    }
    else{
        ticks_FL--;
    }
    

    portEXIT_CRITICAL_ISR(&encoder_mux);
}

static void IRAM_ATTR encoderFRISR()
{
    bool c1 = digitalRead(RoverPins::C1_FR);
    bool c2 = digitalRead(RoverPins::C2_FR);

    portENTER_CRITICAL_ISR(&encoder_mux);
    //ticks_FR++;

    
    if(c1 == c2)
    {
        ticks_FR++;
    }
    else{
        ticks_FR--;
    }
    

    portEXIT_CRITICAL_ISR(&encoder_mux);
}


static void IRAM_ATTR encoderBLISR()
{
    bool c1 = digitalRead(RoverPins::C1_BL);
    bool c2 = digitalRead(RoverPins::C2_BL);

    portENTER_CRITICAL_ISR(&encoder_mux);

    if(c1 == c2)
    {
        ticks_BL++;
    }
    else{
        ticks_BL--;
    }


    //ticks_BL++;
    portEXIT_CRITICAL_ISR(&encoder_mux);
}

static void IRAM_ATTR encoderBRISR()
{
    bool c1 = digitalRead(RoverPins::C1_BR);
    bool c2 = digitalRead(RoverPins::C2_BR);

    portENTER_CRITICAL_ISR(&encoder_mux);
    //ticks_BR++;

    if(c1 == c2)
    {
        ticks_BR++;
    }
    else{
        ticks_BR--;
    }



    portEXIT_CRITICAL_ISR(&encoder_mux);
}
//change tells esp when to trigger interupt
//options are rising, falling. change(low-high and high-low)
void initializeEncoders()
{
    pinMode(RoverPins::C1_FL, INPUT);
    pinMode(RoverPins::C2_FL, INPUT);

    pinMode(RoverPins::C1_FR, INPUT);
    pinMode(RoverPins::C2_FR, INPUT);

    pinMode(RoverPins::C1_BL, INPUT);
    pinMode(RoverPins::C2_BL, INPUT);

    pinMode(RoverPins::C1_BR, INPUT);
    pinMode(RoverPins::C2_BR, INPUT);

    attachInterrupt(
        digitalPinToInterrupt(RoverPins::C1_FL),
        encoderFLISR,
        CHANGE
        //RISING
    );

    attachInterrupt(
        digitalPinToInterrupt(RoverPins::C1_FR),
        encoderFRISR,
        CHANGE
        //RISING
    );

    attachInterrupt(
        digitalPinToInterrupt(RoverPins::C1_BL),
        encoderBLISR,
        CHANGE
        //RISING
    );

    attachInterrupt(
        digitalPinToInterrupt(RoverPins::C1_BR),
        encoderBRISR,
        CHANGE
        //RISING
    );
}



void getEncoderCounts(
    int32_t &fl,
    int32_t &fr,
    int32_t &bl,
    int32_t &br
)
{
    portENTER_CRITICAL(&encoder_mux);

    fl = ticks_FL;
    fr = ticks_FR;
    bl = ticks_BL;
    br = ticks_BR;

    portEXIT_CRITICAL(&encoder_mux);
}


