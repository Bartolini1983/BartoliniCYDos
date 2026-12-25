#pragma once
TFT_eSPI tft;
SPIClass touchSPI(VSPI);
SPIClass sdSPI(VSPI);
XPT2046_Touchscreen ts(TP_CS,TP_IRQ);
Preferences prefs;
enum Screen {HOME,SETTINGS,SHOP,NETWORK,SYSTEM,RADAR,MAP,SMART,SPOTIFY,GAMES,MESSAGES};
Screen screen=HOME;
uint8_t rotation=1,city=0;
bool checked[SHOP_COUNT]={},sdOK=false,idleScreen=false;
uint32_t lastActivity=0,lastTap=0;
struct Cal {int16_t ax,ay,bx,by;};
Cal cal={};
const uint16_t BG=0x1082,PANEL=0x2124,ACCENT=0x05FF,WHITE=0xFFFF,MUTED=0x9CD3;
