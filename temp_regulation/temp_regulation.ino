#include "temp_regulation.h"

void setup() {
  Serial.begin(9600);  // Start serial communication for debugging

  // Initialize the LCD
  lcd.begin();
  lcd.backlight();
  setupIR();
  dht.begin();

  // Initialize the button pins as input with internal pull-up resistors
  pinMode(nextPin, INPUT_PULLUP);
  pinMode(prevPin, INPUT_PULLUP);
  pinMode(okPin, INPUT_PULLUP);

  // Attach interrupts to the buttons
  attachInterrupt(digitalPinToInterrupt(okPin), okButtonISR, FALLING);

  // Display initial message
  lcd.setCursor(0, 0);
  lcd.print("Ready for Input");
  Serial.println("Setup complete.");
}

void loop() {
  nextButton();
  prevButton();
  //okButton();
  homeScreen();
  screen2OptionToggle(buttonStateCounter);
  IRvalueJoin();

  //****MANUAL CONTROL****
  if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
    bool manualMode = true;
    button1Pressed = false;
    IRcmd = "";
    while (manualMode) {
      //button1Pressed = false;
      nextButton();
      prevButton();
      manualControl();
      screen2OptionToggle(buttonStateCounter);
      IRvalueJoin();
      //****FAN****
      if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
        bool stateMode = true;
        button1Pressed = false;
        IRcmd = "";
        while (stateMode) {
          nextButton();
          prevButton();
          manualState();
          IRvalueJoin();
          screen2OptionToggle(buttonStateCounter);
          if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
            msg(gadget1, state1);
            delay(1500);
            button1Pressed = false;
            IRcmd = "";
            stateMode = false;
            manualMode = false;
          }

          else if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
            msg(gadget1, state2);
            delay(1500);
            button1Pressed = false;
            IRcmd = "";
            stateMode = false;
            manualMode = false;
          }
          //EXIT FAN STATE MENU
          if (leftButtonPressed == true || IRcmd == "left") {
            stateMode = false;
            leftButtonPressed = false;
            IRcmd = "";
            buttonStateCounter = 1;
          }
          delay(150);
        }
      }
      //****HEATER****
      if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
        bool stateMode = true;
        button1Pressed = false;
        IRcmd = "";
        while (stateMode) {
          nextButton();
          prevButton();
          manualState();
          IRvalueJoin();
          screen2OptionToggle(buttonStateCounter);
          if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
            msg(gadget2, state1);
            delay(1500);
            button1Pressed = false;
            IRcmd = "";
            stateMode = false;
            manualMode = false;
          }

          else if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
            msg(gadget2, state2);
            delay(1500);
            button1Pressed = false;
            IRcmd = "";
            stateMode = false;
            manualMode = false;
          }
          //EXIT HEATER STATE MENU
          if (leftButtonPressed == true || IRcmd == "left") {
            stateMode = false;
            leftButtonPressed = false;
            IRcmd = "";
            buttonStateCounter = 1;
          }
          delay(150);
        }
      }

      //***EXIT MANUAL MODE MENU
      if (leftButtonPressed == true || IRcmd == "left") {
        manualMode = false;
        leftButtonPressed = false;
        IRcmd = "";
        buttonStateCounter = 1;
      }
      delay(150);
    }
  }

  //******AUTO CONTROL *******
  if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
    bool autoMode = true;
    button1Pressed = false;
    IRcmd = "";
    //***AUTO MODE MENU
    while (autoMode) {
      //button1Pressed = false;
      nextButton();
      prevButton();
      autoControl();
      screen2OptionToggle(buttonStateCounter);
      IRvalueJoin();
      //***TIMER MODE MENU
      if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
        bool timerMode = true;
        button1Pressed = false;
        IRcmd = "";
        while (timerMode) {
          nextButton();
          prevButton();
          timer();
          IRvalueJoin();
          screen2OptionToggle(buttonStateCounter);
          //***EACH GADGET MENU
          if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
            bool eachMode = true;
            button1Pressed = false;
            IRcmd = "";
            while (eachMode) {
              nextButton();
              prevButton();
              each();
              IRvalueJoin();
              screen2OptionToggle(buttonStateCounter);
              //***FAN TIMER OPTION
              if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
                bool fanDurationMode = true;
                button1Pressed = false;
                IRcmd = "";
                lcd.clear();
                //***FAN DURATION MENU
                while (fanDurationMode) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  lcd.setCursor(0, 0);
                  lcd.print("Enter duration");
                  lcd.setCursor(0, 1);
                  lcd.print(decodedIRvalue + " min");
                  //lcd.setCursor(3,1);
                  //lcd.print("min");
                  int duration = decodedIRvalue.toInt();

                  if (button1Pressed || IRcmd == "enter") {
                    bool countdownMode = true;
                    button1Pressed = false;
                    IRcmd = "";
                    lcd.clear();
                    while (countdownMode) {
                      prevButton();
                      msg(gadget1, state1);
                      delay(2500);
                      bool getRem = true;
                      getRemMin(duration, getRem, gadget1, state2);
                      //getRem = false;
                      button1Pressed = false;
                      IRcmd = "";
                      decodedIRvalue = "";
                      countdownMode = false;
                      fanDurationMode = false;
                      eachMode = false;
                      timerMode = false;
                      autoMode = false;
                    }
                  }
                  //***EXIT FAN TIMER OPTION
                  if (leftButtonPressed == true || IRcmd == "left") {
                    fanDurationMode = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                  }
                }
              }
              //****HEATER TIMER OPTION
              else if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
                bool heaterDurationMode = true;
                button1Pressed = false;
                IRcmd = "";
                lcd.clear();
                //***HEATER DURATION MENU
                while (heaterDurationMode) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  lcd.setCursor(0, 0);
                  lcd.print("Enter duration");
                  lcd.setCursor(0, 1);
                  lcd.print(decodedIRvalue + " min");
                  //lcd.setCursor(3,1);
                  //lcd.print("min");
                  int duration = decodedIRvalue.toInt();

                  if (button1Pressed || IRcmd == "enter") {
                    bool countdownMode = true;
                    button1Pressed = false;
                    IRcmd = "";
                    lcd.clear();
                    while (countdownMode) {
                      prevButton();
                      msg(gadget2, state1);
                      delay(2500);
                      bool getRem = true;
                      getRemMin(duration, getRem, gadget2, state2);
                      //getRem = false;
                      button1Pressed = false;
                      IRcmd = "";
                      decodedIRvalue = "";
                      countdownMode = false;
                      heaterDurationMode = false;
                      eachMode = false;
                      timerMode = false;
                      autoMode = false;
                    }
                  }
                  //***EXIT HEATER TIMER OPTION
                  if (leftButtonPressed == true || IRcmd == "left") {
                    heaterDurationMode = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                  }
                }
              }
              //***EXIT EACH OPTION
              if (leftButtonPressed == true || IRcmd == "left") {
                eachMode = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
              }

              delay(150);
            }
            delay(150);
          }
          //***SEQUENCE MENU
          if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
            bool sequenceMode = true;
            button1Pressed = false;
            IRcmd = "";
            while (sequenceMode) {
              nextButton();
              prevButton();
              sequence();
              IRvalueJoin();
              screen2OptionToggle(buttonStateCounter);
              //***FAN-HEATER TIMER OPTION
              if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
                bool fanDurationMode = true;
                button1Pressed = false;
                IRcmd = "";
                lcd.clear();
                //***FAN-HEATER DURATION MENU
                while (fanDurationMode) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  lcd.setCursor(0, 0);
                  lcd.print("Fan duration:");
                  lcd.setCursor(0, 1);
                  lcd.print(">");
                  lcd.print(decodedIRvalue + " min");
                  lcd.setCursor(0, 2);
                  lcd.print("Heater duration:");
                  lcd.setCursor(0, 3);
                  lcd.print(" min");
                  //lcd.setCursor(3,1);
                  //lcd.print("min");
                  fan_duration = decodedIRvalue.toInt();
                  if (button1Pressed || IRcmd == "enter") {
                    bool heaterDurationMode = true;
                    button1Pressed = false;
                    IRcmd = "";
                    decodedIRvalue = "";
                    lcd.clear();
                    while (heaterDurationMode) {
                      nextButton();
                      prevButton();
                      IRvalueJoin();
                      lcd.setCursor(0, 0);
                      lcd.print("Fan duration:");
                      lcd.setCursor(0, 1);
                      lcd.print(fan_duration);
                      lcd.print(" min");
                      lcd.setCursor(0, 2);
                      lcd.print("Heater duration:");
                      lcd.setCursor(0, 3);
                      lcd.print(">");
                      lcd.print(decodedIRvalue + " min");
                      int heater_duration = decodedIRvalue.toInt();

                      if (button1Pressed || IRcmd == "enter") {
                        bool countdownMode = true;
                        button1Pressed = false;
                        IRcmd = "";
                        lcd.clear();
                        while (countdownMode) {
                          prevButton();
                          msg(gadget1, state1);
                          delay(2500);
                          //bool getRem = true;
                          getRemMin(fan_duration, true, gadget1, state2);
                          msg(gadget2, state1);
                          delay(2500);
                          getRemMin(heater_duration, true, gadget2, state2);
                          //getRem = false;
                          fan_duration = 0;
                          heater_duration = 0;
                          button1Pressed = false;
                          IRcmd = "";
                          decodedIRvalue = "";
                          countdownMode = false;
                          heaterDurationMode = false;
                          fanDurationMode = false;
                          sequenceMode = false;
                          timerMode = false;
                          autoMode = false;
                        }
                      }
                    }
                  }


                  //***EXIT FAN-HEATER TIMER OPTION
                  if (leftButtonPressed == true || IRcmd == "left") {
                    fanDurationMode = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                  }
                }
              }
              //****HEATER-FAN TIMER OPTION
              else if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
                bool heaterDurationMode = true;
                button1Pressed = false;
                IRcmd = "";
                lcd.clear();
                //***HEATER-FAN DURATION MENU
                while (heaterDurationMode) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  lcd.setCursor(0, 0);
                  lcd.print("Heater duration:");
                  lcd.setCursor(0, 1);
                  lcd.print(">");
                  lcd.print(decodedIRvalue + " min");
                  lcd.setCursor(0, 2);
                  lcd.print("Fan duration:");
                  lcd.setCursor(0, 3);
                  lcd.print(" min");
                  //lcd.setCursor(3,1);
                  //lcd.print("min");
                  heater_duration = decodedIRvalue.toInt();
                  if (button1Pressed || IRcmd == "enter") {
                    bool fanDurationMode = true;
                    button1Pressed = false;
                    IRcmd = "";
                    decodedIRvalue = "";
                    lcd.clear();
                    while (fanDurationMode) {
                      nextButton();
                      prevButton();
                      IRvalueJoin();
                      lcd.setCursor(0, 0);
                      lcd.print("Heater duration:");
                      lcd.setCursor(0, 1);
                      lcd.print(heater_duration);
                      lcd.print(" min");
                      lcd.setCursor(0, 2);
                      lcd.print("Fan duration:");
                      lcd.setCursor(0, 3);
                      lcd.print(">");
                      lcd.print(decodedIRvalue + " min");
                      int fan_duration = decodedIRvalue.toInt();

                      if (button1Pressed || IRcmd == "enter") {
                        bool countdownMode = true;
                        button1Pressed = false;
                        IRcmd = "";
                        lcd.clear();
                        while (countdownMode) {
                          prevButton();
                          msg(gadget2, state1);
                          delay(2500);
                          //bool getRem = true;
                          getRemMin(heater_duration, true, gadget2, state2);
                          msg(gadget1, state1);
                          delay(2500);
                          getRemMin(fan_duration, true, gadget1, state2);
                          //getRem = false;
                          fan_duration = 0;
                          heater_duration = 0;
                          button1Pressed = false;
                          IRcmd = "";
                          decodedIRvalue = "";
                          countdownMode = false;
                          heaterDurationMode = false;
                          fanDurationMode = false;
                          sequenceMode = false;
                          timerMode = false;
                          autoMode = false;
                        }
                      }
                    }
                  }


                  //***EXIT FAN-HEATER TIMER OPTION
                  if (leftButtonPressed == true || IRcmd == "left") {
                    heaterDurationMode = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                  }
                }
              }
              //***EXIT SEQUENCE OPTION
              if (leftButtonPressed == true || IRcmd == "left") {
                sequenceMode = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
              }

              delay(150);
            }
            delay(150);
          }
          delay(150);
        }
        delay(150);
      }

      //****SENSOR****
      if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
        bool sensorMode = true;
        button1Pressed = false;
        IRcmd = "";
        lcd.clear();
        while (sensorMode) {
          nextButton();
          prevButton();
          IRvalueJoin();
          sensorScreen();
          screen2OptionToggle(buttonStateCounter);
          //RESUME OFFICE_A SENSOR CHECK
          if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter") && hibernateA == true) {
            button1Pressed = false;
            IRcmd = "";
            lcd.clear();
            bool sensorCheck = true;
            while (sensorCheck) {
              nextButton();
              prevButton();
              IRvalueJoin();
              dht_reading();
              //***TURN FAN ON
              if (tempDeg > officeA_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeA_set_temp);
                lcd.setCursor(8, 3);
                lcd.print("FAN is ON");
                //msg(gadget1,state1);
              }
              //***TURN HEATER
              else if (tempDeg < officeA_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeA_set_temp);
                lcd.setCursor(8, 3);
                //msg(gadget2,state1);
                lcd.print("HEATER is ON");
              }

              else if (tempDeg == officeA_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeA_set_temp);
                lcd.setCursor(8, 3);
                lcd.print("Desired Temp");
              }
              //***EXIT SENSOR_CHECK MODE
              if (leftButtonPressed == true || IRcmd == "left") {
                officeA_set_temp = 0;
                sensorCheck = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
                decodedIRvalue = "";
                lcd.clear();
                hibernateA = false;
              }

              //***HIBERNATE SENSOR_CHECK MODE
              if (rightButtonPressed == true || IRcmd == "right") {
                officeA_set_temp = officeA_set_temp;
                sensorCheck = false;
                rightButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
                decodedIRvalue = "";
                lcd.clear();
                hibernateA = true;
              }
              delay(100);
            }
          }

          //RESUME OFFICE_B SENSOR CHECK
          if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter") && hibernateB == true) {
            button1Pressed = false;
            IRcmd = "";
            lcd.clear();
            bool sensorCheck = true;
            while (sensorCheck) {
              nextButton();
              prevButton();
              IRvalueJoin();
              dht_reading();
              //***TURN FAN ON
              if (tempDeg > officeB_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeB_set_temp);
                lcd.setCursor(8, 3);
                lcd.print("FAN is ON");
                //msg(gadget1,state1);
              }
              //***TURN HEATER
              else if (tempDeg < officeB_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeB_set_temp);
                lcd.setCursor(8, 3);
                //msg(gadget2,state1);
                lcd.print("HEATER is ON");
              }

              else if (tempDeg == officeB_set_temp) {
                lcd.clear();
                sensor_msg(tempDeg, hum, officeB_set_temp);
                lcd.setCursor(8, 3);
                lcd.print("Desired Temp");
              }
              //***EXIT SENSOR_CHECK MODE
              if (leftButtonPressed == true || IRcmd == "left") {
                officeB_set_temp = 0;
                sensorCheck = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
                decodedIRvalue = "";
                lcd.clear();
                hibernateB = false;
              }

              //***HIBERNATE SENSOR_CHECK MODE
              if (rightButtonPressed == true || IRcmd == "right") {
                officeB_set_temp = officeB_set_temp;
                sensorCheck = false;
                rightButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
                decodedIRvalue = "";
                lcd.clear();
                hibernateB = true;
              }
              delay(100);
            }
          }
          //OFFICE A MENU
          else if (buttonStateCounter == 1 && (button1Pressed || IRcmd == "enter")) {
            button1Pressed = false;
            IRcmd = "";
            lcd.clear();
            bool officeA = true;
            while (officeA) {
              nextButton();
              prevButton();
              IRvalueJoin();
              lcd.setCursor(0, 0);
              lcd.print("Office A");
              lcd.setCursor(0, 1);
              lcd.print("Desired Temp: ");
              lcd.print(decodedIRvalue + char(223) + "C");
              set_temp = decodedIRvalue.toFloat();
              if (button1Pressed || IRcmd == "enter") {
                IRcmd = "";
                button1Pressed = false;
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Temp set for " + String(set_temp) + char(223) + "C");
                delay(2500);
                bool sensorCheck = true;
                lcd.clear();
                while (sensorCheck) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  dht_reading();
                  //***TURN FAN ON
                  if (tempDeg > set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    lcd.print("FAN is ON");
                    //msg(gadget1,state1);
                  }
                  //***TURN HEATER
                  else if (tempDeg < set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    //msg(gadget2,state1);
                    lcd.print("HEATER is ON");
                  }

                  else if (tempDeg == set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    lcd.print("Desired Temp");
                  }
                  //***EXIT SENSOR_CHECK MODE
                  if (leftButtonPressed == true || IRcmd == "left") {
                    sensorCheck = false;
                    hibernateA = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                    decodedIRvalue = "";
                    set_temp = 0;
                    officeA_set_temp = 0;
                    lcd.clear();
                  }

                  //***HIBERNATE SENSOR_CHECK MODE
                  if (rightButtonPressed == true || IRcmd == "right") {
                    officeA_set_temp = set_temp;
                    sensorCheck = false;
                    officeA = false;
                    rightButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                    decodedIRvalue = "";
                    lcd.clear();
                    hibernateA = true;
                  }

                  delay(100);
                }
              }
              //EXIT OFFICE_A MENU
              if (leftButtonPressed == true || IRcmd == "left") {
                officeA = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
              }
              delay(150);
            }
          }

          //OFFICE_B MENU
          else if (buttonStateCounter == 2 && (button1Pressed || IRcmd == "enter")) {
            button1Pressed = false;
            IRcmd = "";
            lcd.clear();
            bool officeB = true;
            while (officeB) {
              nextButton();
              prevButton();
              IRvalueJoin();
              lcd.setCursor(0, 0);
              lcd.print("Office B");
              lcd.setCursor(0, 1);
              lcd.print("Desired Temp: ");
              lcd.print(decodedIRvalue + char(223) + "C");
              set_temp = decodedIRvalue.toFloat();
              if (button1Pressed || IRcmd == "enter") {
                IRcmd = "";
                button1Pressed = false;
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Temp set for " + String(set_temp) + char(223) + "C");
                delay(2500);
                bool sensorCheck = true;
                lcd.clear();
                while (sensorCheck) {
                  nextButton();
                  prevButton();
                  IRvalueJoin();
                  dht_reading();
                  //***TURN FAN ON
                  if (tempDeg > set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    lcd.print("FAN is ON");
                    //msg(gadget1,state1);
                  }
                  //***TURN HEATER
                  else if (tempDeg < set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    //msg(gadget2,state1);
                    lcd.print("HEATER is ON");
                  }

                  else if (tempDeg == set_temp) {
                    lcd.clear();
                    sensor_msg(tempDeg, hum, set_temp);
                    lcd.setCursor(8, 3);
                    lcd.print("Desired Temp");
                  }
                  //***EXIT SENSOR_CHECK MODE
                  if (leftButtonPressed == true || IRcmd == "left") {
                    set_temp = 0;
                    officeB_set_temp = 0;
                    sensorCheck = false;
                    leftButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                    decodedIRvalue = "";
                    lcd.clear();
                    hibernateB = false;
                  }

                  //***HIBERNATE SENSOR_CHECK MODE
                  if (rightButtonPressed == true || IRcmd == "right") {
                    officeB_set_temp = set_temp;
                    sensorCheck = false;
                    officeB = false;
                    rightButtonPressed = false;
                    IRcmd = "";
                    buttonStateCounter = 1;
                    decodedIRvalue = "";
                    lcd.clear();
                    hibernateB = true;
                  }
                  delay(100);
                }
              }
              //EXIT OFFICE_B MENU
              if (leftButtonPressed == true || IRcmd == "left") {
                officeB = false;
                leftButtonPressed = false;
                IRcmd = "";
                buttonStateCounter = 1;
              }
              delay(150);
            }
          }

          //EXIT SENSOR MENU
          if (leftButtonPressed == true || IRcmd == "left") {
            sensorMode = false;
            leftButtonPressed = false;
            IRcmd = "";
            buttonStateCounter = 1;
          }
          delay(150);
        }
      }
      delay(150);
      //***EXIT AUTO MODE MENU
      if (leftButtonPressed == true || IRcmd == "left") {
        autoMode = false;
        leftButtonPressed = false;
        IRcmd = "";
        buttonStateCounter = 1;
      }
    }
  }




  delay(150);
}

