#pragma once
// CYD two-USB, ST7789 TFT configured in your existing TFT_eSPI/User_Setup.h
static const int TP_IRQ=36,TP_MOSI=32,TP_MISO=39,TP_CLK=25,TP_CS=33;
static const int SD_CS=5,SD_CLK=18,SD_MISO=19,SD_MOSI=23;
static const char* const CITIES[]={"Gdynia","Gdansk","Warszawa","Krakow","London"};
static const int CITY_COUNT=5;
static const char* const ITEMS[]={"Chleb","Mleko","Jajka","Maslo","Kawa","Warzywa"};
static const int SHOP_COUNT=6;
