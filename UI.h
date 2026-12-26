#pragma once
void txt(String s,int x,int y,uint16_t c=WHITE,int font=2){tft.setTextColor(c,BG);tft.drawString(s,x,y,font);}
void box(String s,int x,int y,int w,int h,bool active){uint16_t c=active?ACCENT:PANEL;tft.fillRoundRect(x,y,w,h,7,c);tft.drawRoundRect(x,y,w,h,7,active?ACCENT:BORDER);tft.setTextColor(active?BG:WHITE,c);tft.drawCentreString(s,x+w/2,y+h/2-8,2);}
void head(String s){tft.fillScreen(BG);tft.fillRect(0,0,tft.width(),33,PANEL);tft.setTextColor(WHITE,PANEL);tft.drawString("<",9,8,2);tft.drawCentreString(s,tft.width()/2,8,2);tft.drawFastHLine(0,33,tft.width(),ACCENT);}
const char* const NAMES[]={"Pogoda","Smart Home","Spotify","Zakupy","FlightRadar","StormRadar","BartoliniMap","Wiadomosci","Gry","Wi-Fi","Ustawienia","System"};
const Screen PAGES[]={WEATHER,SMART,SPOTIFY,SHOP,RADAR,RADAR,MAP,MESSAGES,GAMES,NETWORK,SETTINGS,SYSTEM};
// Two genuinely different dashboard layouts, sharing one app design system.
void weatherPanel(int x,int y,int w,int h){
 tft.fillRoundRect(x,y,w,h,11,PANEL);tft.drawRoundRect(x,y,w,h,11,ACCENT);
 txt(String(CITIES[city]),x+11,y+9,ACCENT);
 // Weather icon drawn from the actual WMO weather code, not an invented condition.
 int ix=x+w-34,iy=y+29;
 if(weather.valid){if(weather.code<=3){tft.fillCircle(ix,iy,10,TFT_YELLOW);for(int a=0;a<360;a+=45){float rad=a*0.0174533f;tft.drawLine(ix+14*cos(rad),iy+14*sin(rad),ix+20*cos(rad),iy+20*sin(rad),TFT_YELLOW);}}
 else{tft.fillRoundRect(ix-20,iy-2,39,16,7,MUTED);tft.fillCircle(ix-7,iy-6,12,MUTED);tft.fillCircle(ix+8,iy-8,10,MUTED);if(weather.code>=51){for(int k=0;k<3;k++)tft.drawLine(ix-13+k*12,iy+18,ix-17+k*12,iy+25,ACCENT);}}}

 if(weather.valid){
  txt(String(weather.temp,1)+" C",x+11,y+31,WHITE,4);
  txt(weatherCondition(),x+11,y+h-24,MUTED,2);
 }else{
  txt("-- C",x+11,y+31,WHITE,4);
  txt(WiFi.status()==WL_CONNECTED?"Loading weather":"Wi-Fi offline",x+11,y+h-24,MUTED,1);
 }
}
void topBar(){
 int w=tft.width();tft.fillRect(0,0,w,29,PANEL);
 tft.fillRect(0,27,w,2,ACCENT);
 txt("BartoliniCYDos",8,7,WHITE,2);
 String right=weatherClock()+" "+(WiFi.status()==WL_CONNECTED?"WiFi":"OFF");
 tft.setTextColor(ACCENT,PANEL);tft.drawRightString(right,w-7,7,2);
}
void drawHome(){
 screen=HOME;int w=tft.width(),h=tft.height();tft.fillScreen(BG);topBar();
 if(rotation==1){
  if(theme==0){
   weatherPanel(7,36,165,105);
   box("Zakupy",180,36,133,49);box("Radar",180,92,133,49);
   box("Gry",7,149,306,39);
  }else{
   weatherPanel(7,36,182,151);
   box("Mapa",196,36,117,45);box("Zakupy",196,89,117,45);box("Gry",196,142,117,45);
  }
  const char* nav[]={"Start","Mapa","Wi-Fi","Gry","Menu"};
  int cell=w/5;for(int i=0;i<5;i++)box(nav[i],i*cell+2,h-45,cell-4,39,i==0);
 }else{
  weatherPanel(7,36,w-14,112);
  box("Zakupy",7,155,(w-21)/2,48);box("Radar",14+(w-21)/2,155,(w-21)/2,48);
  box("Gry",7,210,(w-21)/2,43);box("Ustaw.",14+(w-21)/2,210,(w-21)/2,43);
  const char* nav[]={"Start","Mapa","Wi-Fi","Menu"};int cell=w/4;for(int i=0;i<4;i++)box(nav[i],i*cell+2,h-40,cell-4,35,i==0);
 }
}
void drawKeyboard(){
 int w=tft.width(),h=tft.height();head(returnScreen==NETWORK?"Haslo Wi-Fi":"Nowy produkt");
 String display=inputText;
 if(returnScreen==NETWORK&&!showPassword){display="";for(int i=0;i<inputText.length();i++)display+='*';}
 if(display.length()>23)display=display.substring(display.length()-23);
 txt(display.length()?display:"Wpisz tekst...",9,39,display.length()?WHITE:MUTED);
 int top=65,kh=(h-top-34)/4,kw=w/10;
 String keys=keyboardNumeric?"1234567890!@#$%&*()-_+=/?.,:;":(keyboardUpper?"QWERTYUIOPASDFGHJKLZXCVBNM":"qwertyuiopasdfghjklzxcvbnm");
 for(int i=0;i<26;i++){int row=i<10?0:(i<19?1:2),col=i<10?i:(i<19?i-10:i-19);int count=row==0?10:(row==1?9:7);int cell=w/count;int ix=col*cell;box(String(keys[i]),ix+1,top+row*kh,cell-2,kh-2);}
 int y=top+3*kh;int unit=w/5;
 box("Aa",0,y,unit-2,kh-2);box(keyboardNumeric?"ABC":"123",unit,y,unit-2,kh-2);box("SPC",unit*2,y,unit-2,kh-2);box("DEL",unit*3,y,unit-2,kh-2);box("OK",unit*4,y,unit-2,kh-2,true);
 box(showPassword?"Hide":"Show",8,h-30,w/3,26);box("Cancel",w-w/3-8,h-30,w/3,26);
}
void drawCurrent(){
 if(screen==HOME){drawHome();return;}if(screen==GAMES&&game){drawGame();return;}if(screen==KEYBOARD){drawKeyboard();return;}
 int w=tft.width(),h=tft.height();String title="Application";
 switch(screen){case BRIGHT:title="Ekran";break;case APPS:title="Aplikacje";break;case WEATHER:title="Pogoda";break;case SETTINGS:title="Ustawienia";break;case SHOP:title="Zakupy";break;case NETWORK:title="Wi-Fi";break;case SYSTEM:title="System";break;case RADAR:title="Radar";break;case MAP:title="BartoliniMap";break;case SMART:title="Smart Home";break;case SPOTIFY:title="Spotify";break;case GAMES:title="Gry";break;case MESSAGES:title="BartoliniLink";break;default:break;}
 head(title);
 if(screen==BRIGHT){
  txt("Jasnosc: "+String(brightness)+"%",12,52,ACCENT);
  tft.fillRoundRect(15,94,w-30,12,6,PANEL);
  tft.fillRoundRect(15,94,(w-30)*brightness/100,12,6,ACCENT);
  box(autoBrightness?"[x] Automatyczna":"[ ] Automatyczna",10,132,w-20,43);
  txt("GPIO21 / sensor GPIO34",12,192,MUTED,1);
 }else if(screen==APPS){
  const char* names[]={"Pogoda","Smart Home","Spotify","Zakupy","Flight radar","Storm radar","BartoliniMap","Wiadomosci","Gry","Wi-Fi","Ustawienia","System"};
  int cols=rotation?3:2;int cw=(w-14-(cols-1)*5)/cols;int rh=42;
  for(int i=0;i<12;i++){int row=i/cols,col=i%cols;int y=39+row*rh;if(y+rh<h-4)box(names[i],7+col*(cw+5),y,cw,rh-4);}
  txt("Menu aplikacji - kolejne moduly w planie",8,h-16,MUTED,1);
 }else if(screen==WEATHER){
  weatherPanel(7,40,w-14,88);
  if(weather.valid){
   txt("Odczuwalna: "+String(weather.feels,1)+" C",9,133);
   txt("Wilgotnosc: "+String(weather.humidity)+"%",9,157);
   txt("Wiatr: "+String(weather.wind,1)+" km/h",9,181);
   txt("Max/Min: "+String(weather.high,0)+"/"+String(weather.low,0)+" C",9,205);
  }else txt(weather.error,9,142,MUTED);
 }else if(screen==SETTINGS){
  box(String("Motyw: ")+(theme?"Amber Cockpit":"CYD Modern"),7,40,w-14,37,true);
  box(rotation?"Orientacja: poziom":"Orientacja: pion",7,81,w-14,37);
  box("Kalibracja dotyku",7,122,w-14,37);
  box("Deep Sleep",7,161,w-14,30);
  box("Ekran / jasnosc",7,195,w-14,32);
 }else if(screen==SHOP){
  int rowH=25;int shown=min(shopCount,6);
  for(int i=0;i<shown;i++){box(String(checked[i]?"[x] ":"[ ] ")+shop[i],7,38+i*rowH,w-14,rowH-2);tft.fillRoundRect(w-43,39+i*rowH,34,rowH-5,4,TFT_MAROON);tft.setTextColor(WHITE,TFT_MAROON);tft.drawCentreString("X",w-26,41+i*rowH,2);}
  box("+ Dodaj produkt",7,h-43,w-14,36,true);
 }else if(screen==NETWORK){
  txt(WiFi.status()==WL_CONNECTED?"Polaczono: "+WiFi.SSID():"Nie polaczono",7,39,ACCENT);
  if(WiFi.status()==WL_CONNECTED)txt(WiFi.localIP().toString(),7,60,MUTED,1);
  int top=75,rowH=29,visible=rotation?4:6;
  for(int i=0;i<visible;i++){int idx=i+networkScroll;if(idx>=networkCount)break;box(networkNames[idx]+" "+String(networkRSSI[idx])+"dBm",7,top+i*rowH,w-14,rowH-2);}
  box("Skanuj",7,h-33,w/3-9,29,true);box("Dalej",w/3+1,h-33,w/3-7,29);box("Usun",2*w/3+1,h-33,w/3-9,29);
  if(statusText.length()&&networkCount==0)txt(statusText,7,100,MUTED);
 }else if(screen==GAMES){
  box("SNAKE",9,43,w-18,43);box("PONG",9,94,w-18,43);box("MEMORY",9,145,w-18,43);
 }else if(screen==SYSTEM){
  txt("RAM: "+String(ESP.getFreeHeap())+" B",8,45);
  txt("Flash: "+String(ESP.getFlashChipSize()/1048576)+" MB",8,74);
  txt(sdOK?"microSD: wykryta":"microSD: brak",8,103,sdOK?ACCENT:MUTED);
  txt("Uptime: "+String(millis()/1000)+" s",8,132);
  txt("WiFi zapisane: "+String(prefs.getUChar("wifiN",0)),8,161);
 }else if(screen==MAP){txt("Lokalizacja: "+String(CITIES[city]),8,47,ACCENT);txt("Brak pozycji innych CYD",8,80,MUTED);box("Zmien miasto",7,138,w-14,39,true);
 }else if(screen==RADAR){
  int cx=w/2,cy=(h+30)/2,rr=min(w/2-25,(h-50)/2);
  for(int i=1;i<=3;i++)tft.drawCircle(cx,cy,rr*i/3,BORDER);
  tft.drawFastHLine(cx-rr,cy,rr*2,BORDER);tft.drawFastVLine(cx,cy-rr,rr*2,BORDER);
  tft.drawLine(cx,cy,cx+rr/2,cy-rr/2,ACCENT);
  txt("RADAR | brak danych live",8,38,ACCENT,1);
  txt(String(CITIES[city]),8,h-22,MUTED,1);
  // Radar visualization is an instrument-style grid; no fake aircraft or strikes.

 }else{txt(title,8,49,ACCENT);txt("Integracja jeszcze nieaktywna",8,82,MUTED);}
}
void startKeyboard(Screen ret,String ssid="") {returnScreen=ret;chosenSSID=ssid;inputText="";keyboardUpper=false;keyboardNumeric=false;showPassword=false;screen=KEYBOARD;drawCurrent();}
void keyboardTap(uint16_t x,uint16_t y){
 int w=tft.width(),h=tft.height(),top=65,kh=(h-top-34)/4;
 if(y>=h-30){if(x<w/2){showPassword=!showPassword;drawCurrent();}else{screen=returnScreen;drawCurrent();}return;}
 if(y<top)return;
 int row=(y-top)/kh;
 if(row<3){String keys=keyboardNumeric?"1234567890!@#$%&*()-_+=/?.,:;":(keyboardUpper?"QWERTYUIOPASDFGHJKLZXCVBNM":"qwertyuiopasdfghjklzxcvbnm");int count=row==0?10:(row==1?9:7);int col=min(count-1,(int)x*count/w);int idx=(row==0?0:(row==1?10:19))+col;if(inputText.length()<48)inputText+=keys[idx];}
 else if(row==3){int action=min(4,(int)x*5/w);
  if(action==0)keyboardUpper=!keyboardUpper;
  if(action==1)keyboardNumeric=!keyboardNumeric;
  if(action==2){if(inputText.length()<48)inputText+=' ';}
  if(action==3&&inputText.length())inputText.remove(inputText.length()-1);
  if(action==4){if(returnScreen==NETWORK){screen=NETWORK;head("Wi-Fi");txt("Laczenie...",9,52);tryNetwork(chosenSSID,inputText);}else if(returnScreen==SHOP){if(inputText.length()&&shopCount<12){shop[shopCount]=inputText;checked[shopCount]=false;shopCount++;saveShop();}}screen=returnScreen;drawCurrent();return;}
 }
 drawCurrent();
}
void tap(uint16_t x,uint16_t y){
 int w=tft.width(),h=tft.height();if(screen==KEYBOARD){keyboardTap(x,y);return;}if(screen==GAMES&&game){gameTap(x,y);if(game==0)drawCurrent();else drawGame();return;}
 if(screen==HOME){
 if(rotation==1){
  if(y>=h-45){int n=min(4,(int)x*5/w);screen=(n==0?HOME:n==1?MAP:n==2?NETWORK:n==3?GAMES:APPS);}
  else if(theme==0){screen=(x<175&&y<145?WEATHER:x>=175&&y<88?SHOP:x>=175&&y<145?RADAR:GAMES);}
  else{screen=(x<192?WEATHER:y<85?MAP:y<139?SHOP:GAMES);}
 }else{
  if(y>=h-40){int n=min(3,(int)x*4/w);screen=(n==0?HOME:n==1?MAP:n==2?NETWORK:APPS);}
  else if(y<150)screen=WEATHER;
  else if(y<207)screen=x<w/2?SHOP:RADAR;
  else screen=x<w/2?GAMES:SETTINGS;
 }
 drawCurrent();return;
}
 if(y<35){drawHome();return;}
 if(screen==BRIGHT){if(y>=82&&y<=121){brightness=constrain(map(x,15,w-15,10,100),10,100);saveBrightness();drawCurrent();}else if(y>=132&&y<180){autoBrightness=!autoBrightness;saveBrightness();drawCurrent();}}
 else if(screen==APPS){int cols=rotation?3:2,cw=(w-14-(cols-1)*5)/cols;int row=(y-39)/42,col=(x-7)/(cw+5);int idx=row*cols+col;if(y>=39&&col>=0&&col<cols&&idx>=0&&idx<12){screen=PAGES[idx];drawCurrent();}}
 else if(screen==GAMES){if(y>=43&&y<90)startGame(1);else if(y>=94&&y<141)startGame(2);else if(y>=145&&y<192)startGame(3);drawCurrent();}
 else if(screen==WEATHER){if(y>=40&&y<128){requestWeather();drawCurrent();}}
 else if(screen==SETTINGS){if(y>=40&&y<77){theme=!theme;prefs.putUChar("theme",theme);setTheme();drawCurrent();}
 else if(y>=81&&y<118){rotation=1-rotation;prefs.putUChar("rotation",rotation);tft.setRotation(rotation);ts.setRotation(rotation);if(!loadCalibration())calibrateTouch();drawCurrent();}
 else if(y>=122&&y<159){calibrateTouch();drawCurrent();}else if(y>=161&&y<193)sleepNow();else if(y>=195&&y<230){screen=BRIGHT;drawCurrent();}}
 else if(screen==SHOP){if(y>=h-43){if(shopCount<12)startKeyboard(SHOP);}
 else if(y>=38){int i=(y-38)/25;if(i<shopCount&&i<6){
    if(x>w-48){for(int j=i;j<shopCount-1;j++){shop[j]=shop[j+1];checked[j]=checked[j+1];}shopCount--;saveShop();}
    else checked[i]=!checked[i],saveShop();drawCurrent();}}}
 else if(screen==MAP&&y>=138&&y<177){city=(city+1)%CITY_COUNT;prefs.putUChar("city",city);resetWeather();drawCurrent();}
 else if(screen==NETWORK){if(y>=h-33){if(x<w/3){head("Wi-Fi");txt("Skanowanie...",8,50);scanNetworks();drawCurrent();}else if(x<2*w/3){networkScroll=(networkScroll+1)%max(1,networkCount);drawCurrent();}else{forgetNetworks();networkCount=0;drawCurrent();}}
 else if(y>=75){int idx=networkScroll+(y-75)/29;if(idx>=0&&idx<networkCount)startKeyboard(NETWORK,networkNames[idx]);}}
}
