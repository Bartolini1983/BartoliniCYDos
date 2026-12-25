#pragma once
void text(String s,int x,int y,uint16_t color=WHITE,int font=2){tft.setTextColor(color,BG);tft.drawString(s,x,y,font);}
void button(String s,int x,int y,int w,int h){
  tft.fillRoundRect(x,y,w,h,7,PANEL);
  tft.setTextColor(WHITE,PANEL);tft.drawCentreString(s,x+w/2,y+h/2-7,2);
}
const char* const NAMES[]={"Weather","Smart Home","Spotify","Shopping","Flight radar","Storm radar","BartoliniMap","Messages","Games","Wi-Fi","Settings","System"};
const Screen PAGES[]={RADAR,SMART,SPOTIFY,SHOP,RADAR,RADAR,MAP,MESSAGES,GAMES,NETWORK,SETTINGS,SYSTEM};
void drawHome(){
  screen=HOME;int w=tft.width(),h=tft.height();tft.fillScreen(BG);
  tft.fillRoundRect(5,4,w-10,40,8,PANEL);
  text("BartoliniCYDos",12,8,ACCENT);
  text(String(CITIES[city])+"  WiFi:"+(WiFi.status()==WL_CONNECTED?"ON":"OFF"),12,27,MUTED,1);
  int cols=rotation?4:3,rows=rotation?3:4,gap=4,top=49;
  int cw=(w-gap*(cols+1))/cols,ch=(h-top-23-gap*(rows+1))/rows;
  for(int i=0;i<12;i++)button(NAMES[i],gap+(i%cols)*(cw+gap),top+gap+(i/cols)*(ch+gap),cw,ch);
  text("v0.1.1",8,h-16,MUTED,1);
}
void drawCurrent(){
  if(screen==HOME){drawHome();return;}
  int w=tft.width(),h=tft.height();tft.fillScreen(BG);
  tft.fillRect(0,0,w,33,PANEL);tft.setTextColor(WHITE,PANEL);tft.drawString("<",9,8,2);
  String title="Application";
  switch(screen){case SETTINGS:title="Settings";break;case SHOP:title="Shopping";break;case NETWORK:title="Wi-Fi";break;case SYSTEM:title="System";break;case RADAR:title="Radar";break;case MAP:title="BartoliniMap";break;case SMART:title="Smart Home";break;case SPOTIFY:title="Spotify";break;case GAMES:title="Games";break;case MESSAGES:title="Messages";break;default:break;}
  tft.drawCentreString(title,w/2,8,2);
  if(screen==SETTINGS){
    button(rotation?"Landscape -> Portrait":"Portrait -> Landscape",8,43,w-16,42);
    button("Calibrate touch",8,91,w-16,42);
    button("Deep sleep (BOOT wake)",8,139,w-16,42);
    text("Idle screen after 2 minutes",8,h-23,MUTED,1);
  }else if(screen==SHOP){
    int rh=(h-43)/SHOP_COUNT;
    for(int i=0;i<SHOP_COUNT;i++)button(String(checked[i]?"[x] ":"[ ] ")+ITEMS[i],8,38+i*rh,w-16,rh-3);
  }else if(screen==NETWORK){
    text(WiFi.status()==WL_CONNECTED?"Connected":"Not connected",9,47);
    if(WiFi.status()==WL_CONNECTED)text(WiFi.localIP().toString(),9,74,ACCENT);
    button("Scan Wi-Fi",8,103,w-16,43);
    text("Serial: WIFI:ssid|password",8,159,MUTED);
  }else if(screen==SYSTEM){
    text("Free heap: "+String(ESP.getFreeHeap()),8,46);
    text("Flash: "+String(ESP.getFlashChipSize()/1048576)+" MB",8,75);
    text(sdOK?"microSD: detected":"microSD: not detected",8,104,sdOK?ACCENT:MUTED);
    text("Uptime: "+String(millis()/1000)+" s",8,133);
  }else if(screen==MAP){
    text("Location: "+String(CITIES[city]),8,50,ACCENT);
    text("Device positions: no live data",8,83,MUTED);
    button("Change location",8,139,w-16,43);
  }else if(screen==RADAR){
    text("LIVE DATA NOT CONNECTED",8,49,ACCENT);
    text("No simulated planes/storms",8,81,MUTED);
    text("API integration planned",8,110);
  }else{
    text(title,8,51,ACCENT);
    text("Integration not configured",8,86,MUTED);
    text("No simulated online data",8,117);
  }
}
void tap(uint16_t x,uint16_t y){
  int w=tft.width(),h=tft.height();
  if(screen==HOME){
    int cols=rotation?4:3,rows=rotation?3:4,gap=4,top=49;
    int cw=(w-gap*(cols+1))/cols,ch=(h-top-23-gap*(rows+1))/rows;
    if(x<gap||y<top+gap)return;
    int col=(x-gap)/(cw+gap),row=(y-top-gap)/(ch+gap);
    if(col>=cols||row>=rows)return;
    int index=row*cols+col;if(index<12){screen=PAGES[index];drawCurrent();}
    return;
  }
  if(y<35){drawHome();return;}
  if(screen==SETTINGS){
    if(y>=43&&y<86){rotation=1-rotation;prefs.putUChar("rotation",rotation);tft.setRotation(rotation);ts.setRotation(rotation);if(!loadCalibration())calibrateTouch();drawCurrent();}
    else if(y>=91&&y<134){calibrateTouch();drawCurrent();}
    else if(y>=139&&y<182)sleepNow();
  }else if(screen==SHOP){
    if(y>=38){int idx=(y-38)/((h-43)/SHOP_COUNT);if(idx>=0&&idx<SHOP_COUNT){checked[idx]=!checked[idx];saveShop();drawCurrent();}}
  }else if(screen==MAP&&y>=139&&y<182){city=(city+1)%CITY_COUNT;prefs.putUChar("city",city);drawCurrent();}
  else if(screen==NETWORK&&y>=103&&y<146){
    tft.fillScreen(BG);text("Scanning Wi-Fi...",8,40);
    int n=WiFi.scanNetworks();Serial.printf("Found: %d networks\n",n);
    for(int i=0;i<n&&i<15;i++)Serial.printf("%s (%d dBm)\n",WiFi.SSID(i).c_str(),WiFi.RSSI(i));
    WiFi.scanDelete();drawCurrent();text("Results: Serial Monitor",8,h-22,ACCENT);
  }
}
void handleSerial(){
  if(!Serial.available())return;
  String cmd=Serial.readStringUntil('\n');cmd.trim();
  if(cmd=="STATUS")Serial.printf("SD=%d heap=%u rotation=%d wifi=%d\n",sdOK,ESP.getFreeHeap(),rotation,WiFi.status());
  else if(cmd=="CAL"){calibrateTouch();drawCurrent();}
  else if(cmd.startsWith("CITY:")){int c=cmd.substring(5).toInt();if(c>=0&&c<CITY_COUNT){city=c;prefs.putUChar("city",city);drawCurrent();}}
  else if(cmd.startsWith("WIFI:")){String a=cmd.substring(5);int sep=a.indexOf('|');if(sep>0){String ssid=a.substring(0,sep),pw=a.substring(sep+1);WiFi.begin(ssid.c_str(),pw.c_str());Serial.println("Connecting...");}}
}
