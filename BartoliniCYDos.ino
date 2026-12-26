// BartoliniCYDos v0.4.0 - modular ESP32 CYD ST7789 + XPT2046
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
#include "BartoliniNetwork.h"
#include "WeatherService.h"
#include "PowerFX.h"
#include "Arcade.h"
#include "UI.h"
void setup(){
 Serial.begin(115200);prefs.begin("bartolini",false);
 rotation=prefs.getUChar("rotation",1)==0?0:1;city=prefs.getUChar("city",0);if(city>=CITY_COUNT)city=0;theme=prefs.getUChar("theme",0)?1:0;setTheme();
 tft.init();tft.setRotation(rotation);checkSD();initTouch();if(!loadCalibration())calibrateTouch();
 loadShop();powerInit();connectSaved();setupClock();lastActivity=millis();drawHome();
 Serial.println("BartoliniCYDos v0.4.0: STATUS, CAL, CITY:0..4");
}
void loop(){
 powerTick();gameUpdate();
 if(WiFi.status()==WL_CONNECTED && (weather.lastAttempt==0 || millis()-weather.lastAttempt>900000UL)){requestWeather();if(screen==HOME||screen==WEATHER)drawCurrent();}
 if(Serial.available()){String cmd=Serial.readStringUntil('\n');cmd.trim();if(cmd=="STATUS")Serial.printf("SD=%d RAM=%u WiFi=%d\n",sdOK,ESP.getFreeHeap(),WiFi.status());else if(cmd=="CAL"){calibrateTouch();drawCurrent();}else if(cmd.startsWith("CITY:")){int c=cmd.substring(5).toInt();if(c>=0&&c<CITY_COUNT){city=c;prefs.putUChar("city",city);resetWeather();drawCurrent();}}}
 uint16_t x,y;if(readTouch(x,y)&&millis()-lastTap>260){lastTap=millis();lastActivity=millis();if(idleScreen){idleScreen=false;drawCurrent();}else tap(x,y);}
 if(!idleScreen&&millis()-lastActivity>120000UL){idleScreen=true;tft.fillScreen(TFT_BLACK);tft.setTextColor(TFT_DARKGREY,TFT_BLACK);tft.drawCentreString("Tap to resume",tft.width()/2,tft.height()/2,2);}
 delay(15);
}
