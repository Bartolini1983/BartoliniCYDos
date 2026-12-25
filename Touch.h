#pragma once
void drawCurrent();
String calKey(){return rotation?"touchL":"touchP";}
void initTouch(){
  touchSPI.begin(TP_CLK,TP_MISO,TP_MOSI,TP_CS);
  ts.begin(touchSPI);
  ts.setRotation(rotation);
}
bool loadCalibration(){
  if(prefs.getBytesLength(calKey().c_str())!=sizeof(cal))return false;
  prefs.getBytes(calKey().c_str(),&cal,sizeof(cal));
  return abs(cal.bx-cal.ax)>300 && abs(cal.by-cal.ay)>300;
}
TS_Point corner(const char* msg,int x,int y){
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE,TFT_BLACK);
  tft.drawCentreString(msg,tft.width()/2,tft.height()/2,2);
  tft.drawCircle(x,y,9,TFT_CYAN);
  while(ts.touched())delay(20);
  TS_Point p;
  do {delay(20);p=ts.getPoint();} while(p.z<100);
  while(ts.touched())delay(20);
  delay(250);return p;
}
void calibrateTouch(){
  TS_Point a=corner("Touch TOP LEFT",18,18);
  TS_Point b=corner("Touch BOTTOM RIGHT",tft.width()-18,tft.height()-18);
  cal={int16_t(a.x),int16_t(a.y),int16_t(b.x),int16_t(b.y)};
  prefs.putBytes(calKey().c_str(),&cal,sizeof(cal));
}
bool readTouch(uint16_t &x,uint16_t &y){
  if(!ts.touched())return false;
  TS_Point p=ts.getPoint();
  int dx=cal.bx-cal.ax,dy=cal.by-cal.ay;
  if(p.z<100||abs(dx)<100||abs(dy)<100)return false;
  x=constrain(18+(int32_t)(p.x-cal.ax)*(tft.width()-36)/dx,0,tft.width()-1);
  y=constrain(18+(int32_t)(p.y-cal.ay)*(tft.height()-36)/dy,0,tft.height()-1);
  return true;
}
