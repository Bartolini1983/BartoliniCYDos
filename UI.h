#pragma once
void txt(String s,int x,int y,uint16_t c=WHITE,int font=2){tft.setTextColor(c,BG);tft.drawString(s,x,y,font);}
void box(String s,int x,int y,int w,int h,bool active=false){uint16_t c=active?ACCENT:PANEL;tft.fillRoundRect(x,y,w,h,7,c);tft.drawRoundRect(x,y,w,h,7,active?ACCENT:BORDER);tft.setTextColor(active?BG:WHITE,c);tft.drawCentreString(s,x+w/2,y+h/2-8,2);}
void head(String s){tft.fillScreen(BG);tft.fillRect(0,0,tft.width(),33,PANEL);tft.setTextColor(WHITE,PANEL);tft.drawString("<",9,8,2);tft.drawCentreString(s,tft.width()/2,8,2);tft.drawFastHLine(0,33,tft.width(),ACCENT);}
const char* const NAMES[]={"Pogoda","Smart Home","Spotify","Zakupy","FlightRadar","StormRadar","BartoliniMap","Wiadomosci","Gry","Wi-Fi","Ustawienia","System"};
const Screen PAGES[]={RADAR,SMART,SPOTIFY,SHOP,RADAR,RADAR,MAP,MESSAGES,GAMES,NETWORK,SETTINGS,SYSTEM};
void drawHome(){
 screen=HOME;int w=tft.width(),h=tft.height();tft.fillScreen(BG);
 tft.fillRoundRect(5,4,w-10,43,8,PANEL);txt("BartoliniCYDos",12,9,ACCENT);txt(String(CITIES[city])+" | "+(WiFi.status()==WL_CONNECTED?"WiFi ON":"offline"),12,29,MUTED,1);
 int cols=rotation?4:3,rows=rotation?3:4,gap=4,top=50;
 int cw=(w-gap*(cols+1))/cols,ch=(h-top-22-gap*(rows+1))/rows;
 for(int i=0;i<12;i++)box(NAMES[i],gap+(i%cols)*(cw+gap),top+gap+(i/cols)*(ch+gap),cw,ch);
 txt("v0.2.0  |  "+String(theme?"Amber":"Modern"),8,h-17,MUTED,1);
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
 if(screen==HOME){drawHome();return;}if(screen==KEYBOARD){drawKeyboard();return;}
 int w=tft.width(),h=tft.height();String title="Application";
 switch(screen){case SETTINGS:title="Ustawienia";break;case SHOP:title="Zakupy";break;case NETWORK:title="Wi-Fi";break;case SYSTEM:title="System";break;case RADAR:title="Radar";break;case MAP:title="BartoliniMap";break;case SMART:title="Smart Home";break;case SPOTIFY:title="Spotify";break;case GAMES:title="Gry";break;case MESSAGES:title="BartoliniLink";break;default:break;}
 head(title);
 if(screen==SETTINGS){
  box(String("Motyw: ")+(theme?"Amber Cockpit":"CYD Modern"),7,40,w-14,37,true);
  box(rotation?"Orientacja: poziom":"Orientacja: pion",7,81,w-14,37);
  box("Kalibracja dotyku",7,122,w-14,37);
  box("Deep Sleep",7,163,w-14,37);
 }else if(screen==SHOP){
  int rowH=25;int shown=min(shopCount,6);
  for(int i=0;i<shown;i++)box(String(checked[i]?"[x] ":"[ ] ")+shop[i],7,38+i*rowH,w-14,rowH-2);
  box("+ Dodaj produkt",7,h-43,w-14,36,true);
 }else if(screen==NETWORK){
  txt(WiFi.status()==WL_CONNECTED?"Polaczono: "+WiFi.SSID():"Nie polaczono",7,39,ACCENT);
  if(WiFi.status()==WL_CONNECTED)txt(WiFi.localIP().toString(),7,60,MUTED,1);
  int top=75,rowH=29,visible=rotation?4:6;
  for(int i=0;i<visible;i++){int idx=i+networkScroll;if(idx>=networkCount)break;box(networkNames[idx]+" "+String(networkRSSI[idx])+"dBm",7,top+i*rowH,w-14,rowH-2);}
  box("Skanuj",7,h-33,w/3-9,29,true);box("Dalej",w/3+1,h-33,w/3-7,29);box("Usun",2*w/3+1,h-33,w/3-9,29);
  if(statusText.length()&&networkCount==0)txt(statusText,7,100,MUTED);
 }else if(screen==SYSTEM){
  txt("RAM: "+String(ESP.getFreeHeap())+" B",8,45);
  txt("Flash: "+String(ESP.getFlashChipSize()/1048576)+" MB",8,74);
  txt(sdOK?"microSD: wykryta":"microSD: brak",8,103,sdOK?ACCENT:MUTED);
  txt("Uptime: "+String(millis()/1000)+" s",8,132);
  txt("WiFi zapisane: "+String(prefs.getUChar("wifiN",0)),8,161);
 }else if(screen==MAP){txt("Lokalizacja: "+String(CITIES[city]),8,47,ACCENT);txt("Brak pozycji innych CYD",8,80,MUTED);box("Zmien miasto",7,138,w-14,39,true);
 }else if(screen==RADAR){txt("BRAK DANYCH LIVE",8,49,ACCENT);txt("Loty / burze: API w planie",8,80,MUTED);txt("Lokalizacja: "+String(CITIES[city]),8,112);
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
 int w=tft.width(),h=tft.height();if(screen==KEYBOARD){keyboardTap(x,y);return;}
 if(screen==HOME){int cols=rotation?4:3,rows=rotation?3:4,gap=4,top=50;int cw=(w-gap*(cols+1))/cols,ch=(h-top-22-gap*(rows+1))/rows;if(x<gap||y<top+gap)return;int col=(x-gap)/(cw+gap),row=(y-top-gap)/(ch+gap);if(col<cols&&row<rows){int i=row*cols+col;if(i<12){screen=PAGES[i];drawCurrent();}}return;}
 if(y<35){drawHome();return;}
 if(screen==SETTINGS){if(y>=40&&y<77){theme=!theme;prefs.putUChar("theme",theme);setTheme();drawCurrent();}
 else if(y>=81&&y<118){rotation=1-rotation;prefs.putUChar("rotation",rotation);tft.setRotation(rotation);ts.setRotation(rotation);if(!loadCalibration())calibrateTouch();drawCurrent();}
 else if(y>=122&&y<159){calibrateTouch();drawCurrent();}else if(y>=163&&y<200)sleepNow();}
 else if(screen==SHOP){if(y>=h-43){if(shopCount<12)startKeyboard(SHOP);}
 else if(y>=38){int i=(y-38)/25;if(i<shopCount&&i<6){checked[i]=!checked[i];saveShop();drawCurrent();}}}
 else if(screen==MAP&&y>=138&&y<177){city=(city+1)%CITY_COUNT;prefs.putUChar("city",city);drawCurrent();}
 else if(screen==NETWORK){if(y>=h-33){if(x<w/3){head("Wi-Fi");txt("Skanowanie...",8,50);scanNetworks();drawCurrent();}else if(x<2*w/3){networkScroll=(networkScroll+1)%max(1,networkCount);drawCurrent();}else{forgetNetworks();networkCount=0;drawCurrent();}}
 else if(y>=75){int idx=networkScroll+(y-75)/29;if(idx>=0&&idx<networkCount)startKeyboard(NETWORK,networkNames[idx]);}}
}
