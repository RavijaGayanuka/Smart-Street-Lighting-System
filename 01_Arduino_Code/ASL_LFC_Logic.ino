#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include "RTClib.h"
#include <LiquidCrystal_I2C.h>

// Pin definitions
const int chipSelect = 4;
const int pirPin = 8;
const int trigPin = 7;
const int echoPin = 6;
const int headlightLDR = A0; 
const int acsPin = A1;       
const int skyLDR = A2;       
const int mainLight = 10;    

RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Variables for power calculation
float sensitivity = 185.0; 
float offsetVoltage = 2500; 
double totalSmartEnergy = 0;
double totalNormalEnergy = 0;
float normalCurrent = 400.0; 

void setup() {
  Serial.begin(9600);
  pinMode(pirPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(mainLight, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.print("Calibrating...");

  // Sensor calibration
  long readingSum = 0;
  for(int i = 0; i < 500; i++) {
    readingSum += analogRead(acsPin);
    delay(2);
  }
  offsetVoltage = (readingSum / 500.0) * (5000.0 / 1024.0);
  
  rtc.begin();
  SD.begin(chipSelect);
  lcd.clear();
}

void loop() {
  DateTime now = rtc.now();
  int skyVal = analogRead(skyLDR);
  int headVal = analogRead(headlightLDR); 
  int motion = digitalRead(pirPin);
  
  // --- Ultrasonic distance measurement ---
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 20000); 
  int distance = (duration / 2) / 29.1;

  int pwmValue = 0; 

  // --- Smart Adaptive Logic (Active during night only) --- 
  if (skyVal > 500) { 
    if (motion == HIGH) {
      pwmValue = 255; // Maximum brightness for pedestrians
    } 
    else if (distance > 0 && distance < 50) { 
      // Proportional dimming based on vehicle headlight intensity
      pwmValue = map(headVal, 150, 950, 60, 255); 
      pwmValue = constrain(pwmValue, 60, 255);
    } 
    else {
      pwmValue = 60; // Default idle state dimming
    }
  } else {
    pwmValue = 0; // Turn off during day
  }
  
  analogWrite(mainLight, pwmValue); 

  // --- Current measurement ---
  float current_mA = 0; 

  if (pwmValue > 0) {
    float voltage = (analogRead(acsPin) / 1024.0) * 5000;
    current_mA = ((voltage - offsetVoltage) / sensitivity) * 1000;
    
    // Noise filtering
    if (abs(current_mA) < 10) current_mA = 0; 
    current_mA = abs(current_mA); 
  } else {
    current_mA = 0;
  }

  // --- Energy savings calculation --- 
  float savingPercent = 0; 
  if (pwmValue > 0) {
    totalSmartEnergy += current_mA;
    totalNormalEnergy += normalCurrent;
    if (totalNormalEnergy > 100) {
      savingPercent = ((totalNormalEnergy - totalSmartEnergy) / totalNormalEnergy) * 100.0;
    }
  } else {
    savingPercent = 0.0;
  }
  
  if (savingPercent < 0) savingPercent = 0;

  // --- LCD Display Output ---   lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("S:"); lcd.print(savingPercent, 1); lcd.print("%");
  lcd.print(" P:"); lcd.print(pwmValue); 
  lcd.setCursor(0, 1);
  lcd.print("A:"); lcd.print(current_mA, 0); lcd.print("mA H:"); lcd.print(headVal);

  // --- Data Logging to SD Card ---
  File dataFile = SD.open("smart.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.print(now.timestamp()); dataFile.print(",");
    dataFile.print(current_mA); dataFile.print(",");
    dataFile.print(pwmValue); dataFile.print(",");
    dataFile.println(savingPercent);
    dataFile.close();
  }

  delay(1000);
}