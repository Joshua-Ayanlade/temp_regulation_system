#include "temp_regulation.h"
#include <IRremote.h>

// Pin assignments for the buttons
const int okPin = 2;
const int nextPin = 3;
const int prevPin = 18;

//IR remote pin variable
const int IRpin = 4;

//RTC pin variables
const int CLK = 6;
const int DAT = 7;
const int RST = 8;

//DHT22 pin variable
const int DHTpin = 14;


// Initialize the LCD, set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 20, 4);
//Initialze IR
IRrecv RX(IRpin);
virtuabotixRTC RTC(CLK, DAT, RST);
Bonezegei_DHT22 dht(DHTpin);


// Variables to debounce buttons
volatile bool button1Pressed = false;

//push button
bool acknowledged = false;
bool leftButtonPressed = false;
bool rightButtonPressed = false;

//Variables for button state counter
int buttonStateCounter = 1;

unsigned long previousMillis = 0;
unsigned int delayTime = 300;

//Display variables
String gadget1 = "Fan";
String gadget2 = "Heater";
String state1 = "ON";
String state2 = "OFF";

//IRvariables
unsigned long IRvalue;
String decodedIRvalue = "";
int decodedIRvalueCount = 0;
int decodedIRvalueEnd = 0;
String IRcmd = "";

int fan_duration = 0;
int heater_duration = 0;
float tempDeg, hum;
int set_temp = 0;
bool hibernateA = false;
bool hibernateB = false;
int officeA_set_temp = 0;
int officeB_set_temp = 0;


// --- Function Implementations ---
//To prevent multiple libraries 
void setupIR(){
  RX.enableIRIn();
}


//Ok ISR
void okButtonISR() {
  if (!button1Pressed) {
    button1Pressed = true;
  }
}
//*****NEXT FUNCTION******
void nextButton() {
  int state, currentState;
  if (digitalRead(nextPin) == LOW) {
    state = digitalRead(nextPin);
    millis();
    if ((millis() - previousMillis) > delayTime) {
      currentState = digitalRead(nextPin);
      if (currentState == state) {
        rightButtonPressed = true;
        buttonStateCounter++;
        if (buttonStateCounter > 2) {
          buttonStateCounter = 1;
        }
      } else {
        rightButtonPressed = false;
      }
      previousMillis = millis();
    }
  }
}

//*****PREVIOUS FUNCTION******
void prevButton() {
  int state, currentState;
  if (digitalRead(prevPin) == LOW) {
    state = digitalRead(prevPin);
    millis();
    if ((millis() - previousMillis) > delayTime) {
      currentState = digitalRead(prevPin);
      if (currentState == state) {
        leftButtonPressed = true;
      } else {
        leftButtonPressed = false;
      }
      previousMillis = millis();
    }
  }
}

//IR Remote function
void decodeIR() {
  if (RX.decode()) {
    IRvalue = RX.decodedIRData.decodedRawData;
    delay(150);
    RX.resume();
    //Serial.println(IRvalue,HEX);
  }
}

void IRvalueJoin() {
  decodeIR();
  switch (IRvalue) {
    case 0xE619FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "0";
      IRvalue = 0;
      break;

    case 0xBA45FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "1";
      IRvalue = 0;
      break;

    case 0xB946FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "2";
      IRvalue = 0;
      break;

    case 0xB847FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "3";
      IRvalue = 0;
      break;

    case 0xBB44FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "4";
      IRvalue = 0;
      break;

    case 0xBF40FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "5";
      IRvalue = 0;
      break;

    case 0xBC43FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "6";
      IRvalue = 0;
      break;

    case 0xF807FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "7";
      IRvalue = 0;
      break;

    case 0xEA15FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "8";
      IRvalue = 0;
      break;

    case 0xF609FF00:
      decodedIRvalueCount++;
      decodedIRvalue = decodedIRvalue + "9";
      IRvalue = 0;
      break;

    case 0xF20DFF00:
      decodedIRvalueCount++;
      lcd.clear();
      decodedIRvalue = "";
      IRvalue = 0;
      break;

    case 0xE916FF00:
      IRcmd = "stop";
      IRvalue = 0;
      break;

    case 0xF708FF00:
      IRcmd = "left";
      IRvalue = 0;
      break;

    case 0xA55AFF00:
      IRcmd = "right";
      IRvalue = 0;
      break;

    case 0xE718FF00:
      //IRcmd = "up";
      IRvalue = 0;
      buttonStateCounter -= 1;
      if (buttonStateCounter < 1) {
        buttonStateCounter = 1;
      }
      break;

    case 0xAD52FF00:
      //IRcmd = "down";
      IRvalue = 0;
      buttonStateCounter += 1;
      if (buttonStateCounter > 2) {
        buttonStateCounter = 2;
      }
      break;

    case 0XE31CFF00:
      IRcmd = "enter";
      IRvalue = 0;
      break;

      // case 0xE31CFF00:
      //   IRvalue = 0;
      //   return 10;
      //   break;
  }
}

//RTC function (Calculate remaining time)

void getRemMin(int duration, bool getRem, String gadget, String state) {
  RTC.setDS1302Time(00, 00, 00, 1, 1, 1, 2024);
  RTC.updateTime();
  int initMin = RTC.minutes;
  int initSec = RTC.seconds;
  int setMin = initMin + (duration - 1);
  int setSec = initSec + 59;
  int remMin = 0;
  int remSec = 0;
  //bool getRem = true;
  while (getRem) {
    RTC.updateTime();
    IRvalueJoin();

    int currentMin = RTC.minutes;
    int currentSec = RTC.seconds;
    remMin = setMin - currentMin;
    remSec = setSec - currentSec;
    if (remMin < 0) {
      remMin = 0;
      getRem = false;
      Serial.println("Done");
      msg(gadget, state);
      delay(1500);
    }
    if (button1Pressed || IRcmd == "stop") {
      getRem = false;
      button1Pressed = false;
      IRcmd = "";
    }
    Serial.println("Remaining Time: " + String(remMin) + " : " + String(remSec));
    lcd.setCursor(0, 0);
    lcd.print("Countdown Timer:");
    lcd.setCursor(0, 1);
    lcd.print(String(remMin) + ":" + String(remSec));
    delay(150);
    lcd.clear();
  }
}

//Display Functions
void homeScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Manual Control");
  lcd.setCursor(0, 1);
  lcd.print(" Auto Control");
}

void screen2OptionToggle(int buttonStateCounter) {
  if (buttonStateCounter > 2) {
    buttonStateCounter = 2;
  }
  if (buttonStateCounter < 1) {
    buttonStateCounter = 1;
  }
  switch (buttonStateCounter) {
    case 1:
      lcd.setCursor(0, 0);
      lcd.print(">");
      break;
    case 2:
      lcd.setCursor(0, 1);
      lcd.print(">");
      break;
    default:
      lcd.setCursor(0, 0);
      lcd.print(">");
      break;
  }
}

void screen3OptionToggle(int buttonStateCounter) {
  if (buttonStateCounter > 2) {
    buttonStateCounter = 2;
  }
  if (buttonStateCounter < 1) {
    buttonStateCounter = 1;
  }
  switch (buttonStateCounter) {
    case 1:
      lcd.setCursor(0, 0);
      lcd.print(">");
      break;
    case 2:
      lcd.setCursor(0, 1);
      lcd.print(">");
      break;
    case 3:
      lcd.setCursor(0, 2);
      lcd.print(">");
      break;
    default:
      lcd.setCursor(0, 0);
      lcd.print(">");
      break;
  }
}

void manualControl() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Fan");
  lcd.setCursor(0, 1);
  lcd.print(" Heater");
}

void manualState() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" ON");
  lcd.setCursor(0, 1);
  lcd.print(" OFF");
}

void autoControl() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Timer");
  lcd.setCursor(0, 1);
  lcd.print(" Sensor");
}

void timer() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Each");
  lcd.setCursor(0, 1);
  lcd.print(" Sequence");
}

void each() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Fan");
  lcd.setCursor(0, 1);
  lcd.print(" Heater");
}

void sequence() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Fan->Heater");
  lcd.setCursor(0, 1);
  lcd.print(" Heater->Fan");
}

void sensorScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Office A");
  lcd.setCursor(0, 1);
  lcd.print(" Office B");
}

void msg(String& Gadget, String& State) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(String(Gadget) + " is turned " + String(State));
}

void dht_reading() {
  if (dht.getData()) {
    tempDeg = dht.getTemperature();
    hum = dht.getHumidity();
  }
}

void sensor_msg(float tempDeg, float hum, float set_temp) {
  lcd.setCursor(0, 0);
  lcd.print("Temp: " + String(tempDeg) + char(223) + "C");
  lcd.setCursor(0, 1);
  lcd.print("Humidity: " + String(hum) + "%");
  lcd.setCursor(0, 2);
  lcd.print("Set Temp:" + String(set_temp) + char(223) + "C");
  lcd.setCursor(0, 3);
  lcd.print("Status: ");
}
