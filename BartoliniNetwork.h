#pragma once
// ESP32 WiFi driver stores credentials in flash. We also maintain up to 3 SSIDs in Preferences.
void connectSaved(){
 WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(true);
 int n=prefs.getUChar("wifiN",0);
 if(n>0){String ssid=prefs.getString("wifiS0","");String pw=prefs.getString("wifiP0","");if(ssid.length())WiFi.begin(ssid.c_str(),pw.c_str());}
}
void rememberNetwork(String ssid,String password){
 int n=min(3,(int)prefs.getUChar("wifiN",0));int found=-1;
 for(int i=0;i<n;i++)if(prefs.getString((String("wifiS")+i).c_str(),"")==ssid)found=i;
 if(found>=0){for(int i=found;i>0;i--){prefs.putString((String("wifiS")+i).c_str(),prefs.getString((String("wifiS")+(i-1)).c_str(),""));prefs.putString((String("wifiP")+i).c_str(),prefs.getString((String("wifiP")+(i-1)).c_str(),""));}}
 else {for(int i=min(n,2);i>0;i--){prefs.putString((String("wifiS")+i).c_str(),prefs.getString((String("wifiS")+(i-1)).c_str(),""));prefs.putString((String("wifiP")+i).c_str(),prefs.getString((String("wifiP")+(i-1)).c_str(),""));}n=min(n+1,3);}
 prefs.putString("wifiS0",ssid);prefs.putString("wifiP0",password);prefs.putUChar("wifiN",n);
}
void scanNetworks(){
 networkCount=0;networkScroll=0;statusText="Scanning...";
 int n=WiFi.scanNetworks();
 if(n>0){for(int i=0;i<n&&networkCount<12;i++){String name=WiFi.SSID(i);if(name.length()==0)continue;bool duplicate=false;for(int j=0;j<networkCount;j++)if(networkNames[j]==name)duplicate=true;if(duplicate)continue;networkNames[networkCount]=name;networkRSSI[networkCount]=WiFi.RSSI(i);networkCount++;}}
 WiFi.scanDelete();statusText=String(networkCount)+" networks";
}
void tryNetwork(String ssid,String password){
 chosenSSID=ssid;statusText="Connecting...";
 WiFi.disconnect(false,false);WiFi.begin(ssid.c_str(),password.c_str());
 uint32_t start=millis();while(WiFi.status()!=WL_CONNECTED&&millis()-start<9000){delay(100);}
 if(WiFi.status()==WL_CONNECTED){rememberNetwork(ssid,password);statusText="Connected: "+ssid;}
 else statusText="Failed: check password";
}
void forgetNetworks(){prefs.putUChar("wifiN",0);for(int i=0;i<3;i++){prefs.remove((String("wifiS")+i).c_str());prefs.remove((String("wifiP")+i).c_str());}WiFi.disconnect(true,true);WiFi.mode(WIFI_STA);statusText="Saved networks removed";}
