#pragma once
void checkSD(){
  sdSPI.begin(SD_CLK,SD_MISO,SD_MOSI,SD_CS);
  sdOK=SD.begin(SD_CS,sdSPI,10000000);
  if(sdOK){
    if(!SD.exists("/bartolini"))SD.mkdir("/bartolini");
    File f=SD.open("/bartolini/test.txt",FILE_WRITE);
    if(f){f.println("BartoliniCYDos v0.1.1 SD test OK");f.close();}
  }
  SD.end();
  // VSPI is handed over to touchSPI by initTouch() after this test.
}
void saveShop(){
  for(int i=0;i<SHOP_COUNT;i++)prefs.putBool((String("item")+i).c_str(),checked[i]);
  // In v0.1.1 list is saved to NVS, not SD, to avoid VSPI contention.
}
void sleepNow(){
  tft.fillScreen(TFT_BLACK);
  Serial.println("Deep sleep. Press BOOT to wake, RST to restart.");Serial.flush();
  WiFi.disconnect(true);WiFi.mode(WIFI_OFF);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_0,0);
  delay(200);esp_deep_sleep_start();
}
