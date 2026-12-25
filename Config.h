#pragma once
// Verified on Bartolini's dual USB CYD: ST7789 with TFT_eSPI, XPT2046 separately
const int TP_IRQ=36,TP_MOSI=32,TP_MISO=39,TP_CLK=25,TP_CS=33;
const int SD_CS=5,SD_CLK=18,SD_MISO=19,SD_MOSI=23;
const char* const CITIES[]={"Gdynia","Sopot","Warszawa","Krakow","Gdansk"};
const int CITY_COUNT=5;
