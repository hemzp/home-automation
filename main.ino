#include <ESP32Servo.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <Arduino.h>
#include "driver/gpio.h"
#include <Wire.h>
#include <string.h>
#include <LiquidCrystal_I2C.h>


#define SERVO_PIN_ON 4 //NO CHANGE
#define SERVO_PIN_OFF 5 //NO CHANGE
#define US_SENSOR 6 //change according to pin choosen
#define MOTION_SENSOR 7 //change according to pin choosen


#define ON_POS_ACTIVE   180
#define ON_POS_REST      80
#define OFF_POS_ACTIVE  170
#define OFF_POS_REST     80


Servo switchOn;
Servo switchOff;
TaskHandle_t lightOn_handle;
TaskHandle_t lightOff_handle;



void doLightsOnOnce(void *arg) {
  switchOn.write(ON_POS_ACTIVE);
  vTaskDelay(pdMS_TO_TICKS(2000));
  switchOn.write(ON_POS_REST);
  vTaskDelay(pdMS_TO_TICKS(2000));  
}

void doLightsOffOnce(void *arg) {
  switchOff.write(OFF_POS_ACTIVE);
  vTaskDelay(pdMS_TO_TICKS(2000));
  switchOff.write(OFF_POS_REST);
  vTaskDelay(pdMS_TO_TICKS(2000));
}

void lightsAlarm(void *arg) {
  
}


void sensorTask(void *arg) {
  bool prevStateUS = digitalRead(US_SENSOR);
  bool prevStateMotion = digitalRead(MOTION_SENSOR);
  for(;;) {
    bool currStateUS = digitalRead(US_SENSOR);
    bool currStateMotion = digitalRead(MOTION_SENSOR);
    if((currStateUS != prevStateUS) || (currStateMotion != prevStateMotion)) {
      if(currStateUS || currStateMotion) {
        Serial.println("Motion or US Tripped, High");
        doLightsOnOnce();
        } else {
          Serial.println("Motion or US, Low");
          doLightsOffOnce;
      }
      prevStateUS = currStateUS;
      prevStateMotion = currStateMotion;
    } 
    vTaskDelay(pdMS_TO_TICKS(50)); //50 ms polling rate
  }
}

void setup() {
  Serial.begin(115200);
  switchOn.setPeriodHertz(50);             // Set PWM frequency to 50Hz (standard for most servos)
  switchOff.setPeriodHertz(50);
  switchOn.attach(SERVO_PIN_ON, 500, 2400);    // Attach the servo object to a pin with min/max pulse widths
  switchOff.attach(SERVO_PIN_OFF, 500, 2400);    // Attach the servo object to a pin with min/max pulse widths
  switchOn.write(180);
  switchOff.write(80);                       // Move servo to 0° to start
  vTaskDelay(pdMS_TO_TICKS(500));
  
  pinMode(US_SENSOR, INPUT_PULLDOWN);
  pinMOde(MOTION_SENSOR, INPUT_PULLDOWN);


}

void loop() {}
