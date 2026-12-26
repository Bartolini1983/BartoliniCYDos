#pragma once
TFT_eSPI tft;
SPIClass touchSPI(VSPI),sdSPI(VSPI);
XPT2046_Touchscreen ts(TP_CS,TP_IRQ);
Preferences prefs;
enum Screen {HOME,WEATHER,APPS,BRIGHT,SETTINGS,SHOP,NETWORK,SYSTEM,RADAR,MAP,SMART,SPOTIFY,GAMES,MESSAGES,KEYBOARD};
Screen screen=HOME,returnScreen=HOME;
uint8_t rotation=1,city=0,theme=0;
bool sdOK=false,idleScreen=false,showPassword=false;
uint32_t lastActivity=0,lastTap=0,lastClock=0;
struct Cal {int16_t ax,ay,bx,by;};Cal cal={};
String shop[12];bool checked[12]={};int shopCount=0;
String networkNames[12];int networkRSSI[12];int networkCount=0,networkScroll=0;
String chosenSSID="",inputText="";bool keyboardUpper=false,keyboardNumeric=false;
String statusText="";
uint16_t BG,PANEL,ACCENT,WHITE=0xFFFF,MUTED,BORDER;
void setTheme(){
 if(theme==0){BG=0x0821;PANEL=0x1924;ACCENT=0x4F1B;MUTED=0x9CD3;BORDER=0x32AA;}
 else {BG=0x18C3;PANEL=0x2924;ACCENT=0xFDA8;MUTED=0xCE18;BORDER=0x9AC7;}
}
