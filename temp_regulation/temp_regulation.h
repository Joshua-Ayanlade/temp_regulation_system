#ifndef TEMP_REGULATION_H
#define TEMP_REGULATION_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <virtuabotixRTC.h>
#include <Bonezegei_DHT22.h>
#include <math.h>

class IRrecv;  //To allow to create IRrecv object (extern) to be accessible outside this file

// Pin assignments for the buttons
extern const int okPin;
extern const int nextPin;
extern const int prevPin;

//IR remote pin variable
extern const int IRpin;

//RTC pin variables
extern const int CLK;
extern const int DAT;
extern const int RST;

//DHT22 pin variable
extern const int DHTpin;


// Initialize the LCD, set the LCD address to 0x27 for a 16 chars and 2 line display
extern LiquidCrystal_I2C lcd;
//Initialze IR
extern IRrecv RX;
extern virtuabotixRTC RTC;
extern Bonezegei_DHT22 dht;


// Variables to debounce buttons
extern volatile bool button1Pressed;

//push button
extern bool acknowledged;
extern bool leftButtonPressed;
extern bool rightButtonPressed;

//Variables for button state counter
extern int buttonStateCounter;

extern unsigned long previousMillis;
extern unsigned int delayTime;

//Display variables
extern String gadget1;
extern String gadget2;
extern String state1;
extern String state2;

//IRvariables
extern unsigned long IRvalue;
extern String decodedIRvalue;
extern int decodedIRvalueCount;
extern int decodedIRvalueEnd;
extern String IRcmd;

extern int fan_duration;
extern int heater_duration;
extern float tempDeg, hum;
extern int set_temp;
extern bool hibernateA;
extern bool hibernateB;
extern int officeA_set_temp;
extern int officeB_set_temp;


// --- Function Prototypes ---
void setupIR();

void okButtonISR();
void nextButton();
void prevButton();
void decodeIR();
void IRvalueJoin();
void getRemMin(int duration, bool getRem, String gadget, String state);
void homeScreen();
void screen2OptionToggle(int buttonStateCounter);
void screen3OptionToggle(int buttonStateCounter);
void manualControl();
void manualState();
void autoControl();
void timer();
void each();
void sequence();
void sensorScreen();
void msg(String& Gadget, String& State);
void dht_reading();
void sensor_msg(float tempDeg, float hum, float set_temp);





#endif