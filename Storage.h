#pragma once
void backlight(uint8_t percent);
void rgb(uint8_t red,uint8_t green,uint8_t blue);
void checkSD(){
 sdSPI.begin(SD_CLK,SD_MISO,SD_MOSI,SD_CS);sdOK=SD.begin(SD_CS,sdSPI,10000000);
 if(sdOK){if(!SD.exists("/bartolini"))SD.mkdir("/bartolini");File file=SD.open("/bartolini/test.txt",FILE_WRITE);if(file){file.println("BartoliniCYDos v0.2.0 SD test OK");file.close();}}
 SD.end(); // Release VSPI to touch. SD writes during runtime are deferred to later versions.
}
void saveShop(){prefs.putUChar("shopN",shopCount);for(int i=0;i<shopCount;i++){prefs.putString((String("shop")+i).c_str(),shop[i]);prefs.putBool((String("done")+i).c_str(),checked[i]);}}
void loadShop(){shopCount=min(12,(int)prefs.getUChar("shopN",0));for(int i=0;i<shopCount;i++){shop[i]=prefs.getString((String("shop")+i).c_str(),"");checked[i]=prefs.getBool((String("done")+i).c_str(),false);}if(shopCount==0){const char* defaults[]={"Chleb","Mleko","Jajka","Maslo"};for(int i=0;i<4;i++)shop[i]=defaults[i];shopCount=4;saveShop();}}
void sleepNow(){backlight(0);rgb(0,0,0);tft.fillScreen(TFT_BLACK);Serial.println("Deep sleep: BOOT wake");Serial.flush();WiFi.disconnect(true);WiFi.mode(WIFI_OFF);esp_sleep_enable_ext0_wakeup(GPIO_NUM_0,0);delay(200);esp_deep_sleep_start();}
