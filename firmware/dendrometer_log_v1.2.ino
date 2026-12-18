#include <RTClib.h>
#include "LowPower.h"
#include <SD.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;  // ADS1115 (16-bit)


int analogPin = A0;
int sensorValue = 0;

RTC_DS3231 rtc;
File dataFile;

void wakeup();

void setup() {
  Serial.begin(9600);
  
  rtc.begin();
  SD.begin();
  pinMode(3, INPUT_PULLUP);
  
  
  ///rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  
  
  rtc.clearAlarm(1);
  rtc.setAlarm1(
    rtc.now() + TimeSpan(0, 0, 10, 0),
    DS3231_A1_Minute
  );
  Wire.begin();
  
  if (!ads.begin(0x48)) {   // change if your address differs
    Serial.println("ADS1115 not found!");
    while (1) {}
  }
  ads.setGain(GAIN_ONE);
}

void loop() {
  DateTime now = rtc.now();
   
  int16_t raw = ads.readADC_SingleEnded(0);  
  float v = ads.computeVolts(raw);
   
  Serial.print(now.timestamp(DateTime::TIMESTAMP_FULL));
  Serial.print(",");
  Serial.print(raw);
  Serial.print(","); 
  Serial.println(v, 4);

  
  
  dataFile = SD.open(("data.txt"),FILE_WRITE);   

  if (dataFile) {
    if (dataFile.size() == 0) {   // file is empty → write header
      dataFile.println("timestamp,sensor,voltage");
    }

    dataFile.print(now.timestamp(DateTime::TIMESTAMP_FULL));
    dataFile.print(",");
    dataFile.print(raw);
    dataFile.print(",");
    dataFile.println(v, 4);
  
    dataFile.close();
}
    
  
  // Set the alarm to trigger again in 10 seconds
  rtc.setAlarm1(
    rtc.now() + TimeSpan(0, 0, 10, 0),
    DS3231_A1_Minute
  );
  
  
  delay(1000);


  rtc.clearAlarm(1);

  
  attachInterrupt(digitalPinToInterrupt(3), wakeup, FALLING);
  LowPower.powerDown(SLEEP_FOREVER, ADC_OFF, BOD_OFF); 
  
}

void wakeup() {
  
  detachInterrupt(0);  // Detach interrupt to avoid continuous wake-ups
  // Clear the alarm flag
  
}
