// BartoliniCYDos v0.1.1 - ESP32-2432S028 dual USB, ST7789 + XPT2046
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <SD.h>
#include <WiFi.h>
#include <Preferences.h>
#include <esp_sleep.h>
#include "Config.h"
#include "SystemState.h"
#include "Touch.h"
#include "Storage.h"
#include "UI.h"

void setup() {
  Serial.begin(115200);
  prefs.begin("bartolini", false);
  rotation = prefs.getUChar("rotation", 1) == 0 ? 0 : 1;
  city = prefs.getUChar("city", 0); if(city >= CITY_COUNT) city=0;
  for(int i=0;i<SHOP_COUNT;i++) checked[i]=prefs.getBool((String("item")+i).c_str(),false);
  tft.init(); tft.setRotation(rotation);
  // SD and touch use different wires but the same VSPI controller.
  // Test SD first, close it, then hand VSPI to touch for uninterrupted UI.
  checkSD();
  initTouch();
  if(!loadCalibration()) calibrateTouch();
  WiFi.mode(WIFI_STA);
  lastActivity=millis();
  drawHome();
  Serial.println("BartoliniCYDos v0.1.1: STATUS, CITY:0..4, WIFI:ssid|password, CAL");
}

void loop() {
  handleSerial();
  uint16_t x,y;
  if(readTouch(x,y) && millis()-lastTap>260) {
    lastTap=millis(); lastActivity=millis();
    if(idleScreen){idleScreen=false;drawCurrent();}
    else tap(x,y);
  }
  if(!idleScreen && millis()-lastActivity>120000UL) {
    idleScreen=true; tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_DARKGREY,TFT_BLACK);
    tft.drawCentreString("Tap to resume",tft.width()/2,tft.height()/2,2);
  }
  delay(15);
}
