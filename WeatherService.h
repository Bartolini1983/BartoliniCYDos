#pragma once
// Real data from Open-Meteo. No placeholder temperatures are ever shown as live.
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <time.h>
struct WeatherState {
 bool valid=false; float temp=0,feels=0,wind=0,rain=0,high=0,low=0;
 int humidity=0,code=0; uint32_t lastAttempt=0,lastSuccess=0;
 String error="Not downloaded",observed="";
} weather;
float latitudes[]={54.5189,54.4416,52.2297,50.0647,54.3520};
float longitudes[]={18.5305,18.5601,21.0122,19.9450,18.6466};
// A compact parser for fixed keys in the JSON response, avoiding an extra ArduinoJson dependency.
bool jsonNumber(const String &json,const char* key,float &out){
 String needle=String("\"")+key+"\":";
 int i=json.indexOf(needle);if(i<0)return false;
 i+=needle.length();while(i<(int)json.length()&&json[i]==' ')i++;
 if(i>=json.length()||!(json[i]=='-'||json[i]=='.'||(json[i]>='0'&&json[i]<='9')))return false;
 out=json.substring(i).toFloat();return true;
}
bool jsonDailyFirst(const String &json,const char* key,float &out){
 String needle=String("\"")+key+"\":[";
 int i=json.indexOf(needle);if(i<0)return false;
 i+=needle.length();if(i>=(int)json.length())return false;
 out=json.substring(i).toFloat();return true;
}
void requestWeather(){
 if(WiFi.status()!=WL_CONNECTED){weather.error="Wi-Fi offline";return;}
 weather.lastAttempt=millis();
 String url="https://api.open-meteo.com/v1/forecast?latitude="+String(latitudes[city],4)+"&longitude="+String(longitudes[city],4)+"&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m,precipitation&daily=temperature_2m_max,temperature_2m_min&timezone=auto&forecast_days=1";
 WiFiClientSecure client;
 // CA bundle not provisioned in this beginner build; transport is encrypted but certificate is not verified.
 client.setInsecure();
 HTTPClient http;http.setTimeout(7000);
 if(!http.begin(client,url)){weather.error="HTTPS init failed";return;}
 int code=http.GET();
 if(code!=200){weather.error="HTTP "+String(code);http.end();return;}
 String body=http.getString();http.end();
 int pos=body.indexOf("\"current\":");if(pos<0){weather.error="No current data";return;}
 String current=body.substring(pos);
 float t,f,w,p,hum,condition,hi,lo;
 if(!jsonNumber(current,"temperature_2m",t)||!jsonNumber(current,"apparent_temperature",f)||!jsonNumber(current,"relative_humidity_2m",hum)||!jsonNumber(current,"wind_speed_10m",w)||!jsonNumber(current,"precipitation",p)||!jsonNumber(current,"weather_code",condition)||!jsonDailyFirst(body,"temperature_2m_max",hi)||!jsonDailyFirst(body,"temperature_2m_min",lo)){
  weather.error="JSON fields missing";return;
 }
 weather.temp=t;weather.feels=f;weather.wind=w;weather.rain=p;weather.humidity=(int)hum;weather.code=(int)condition;weather.high=hi;weather.low=lo;
 weather.valid=true;weather.lastSuccess=millis();weather.error="";
 // Record response time if present (API local time); otherwise display age in minutes.
 int ti=current.indexOf("\"time\":\"");
 if(ti>=0){ti+=8;int end=current.indexOf('"',ti);if(end>ti)weather.observed=current.substring(ti,end);}
}
void weatherTick(){
 if(WiFi.status()!=WL_CONNECTED)return;
 if(weather.lastAttempt==0||millis()-weather.lastAttempt>900000UL)requestWeather();
}
void resetWeather(){weather.valid=false;weather.lastAttempt=0;weather.error="Location changed";}
String weatherCondition(){int c=weather.code;if(c==0)return "Clear";if(c<=3)return "Cloudy";if(c<=48)return "Fog";if(c<=67)return "Rain";if(c<=77)return "Snow";if(c<=82)return "Showers";if(c>=95)return "Thunder";return "Mixed";}
String weatherClock(){time_t now=time(nullptr);if(now<1700000000)return "--:--";struct tm info;localtime_r(&now,&info);char b[8];strftime(b,sizeof(b),"%H:%M",&info);return String(b);}
void setupClock(){configTzTime("CET-1CEST,M3.5.0,M10.5.0/3","pool.ntp.org","time.google.com");}
