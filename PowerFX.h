#pragma once
// CYD dual USB: backlight GPIO21 HIGH=on; RGB common-anode LOW=on.
uint8_t brightness=75;bool autoBrightness=false;
void powerInit(){brightness=prefs.getUChar("bright",75);brightness=constrain(brightness,10,100);autoBrightness=prefs.getBool("autoB",false);pinMode(21,OUTPUT);pinMode(4,OUTPUT);pinMode(16,OUTPUT);pinMode(17,OUTPUT);}
void backlight(uint8_t percent){analogWrite(21,map(percent,0,100,0,255));}
void rgb(uint8_t red,uint8_t green,uint8_t blue){analogWrite(4,255-red);analogWrite(16,255-green);analogWrite(17,255-blue);}
void powerTick(){
 static uint32_t last=0;if(millis()-last<35)return;last=millis();
 if(idleScreen){backlight(0);float wave=(sin(millis()/1300.0f)+1.0f)*0.5f;rgb(15+(uint8_t)(105*wave),0,0);}
 else{int b=brightness;if(autoBrightness){int raw=analogRead(34);b=constrain(map(raw,0,4095,25,100),25,100);}backlight(b);rgb(0,90,0);}
}
void saveBrightness(){prefs.putUChar("bright",brightness);prefs.putBool("autoB",autoBrightness);}
