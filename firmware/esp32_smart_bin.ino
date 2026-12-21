#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

#define TRIG_PIN 5
#define ECHO_PIN 18 // Use a voltage divider: HC-SR04 Echo is 5 V, ESP32 GPIO is 3.3 V max.
#define DHT_PIN 4
#define DHT_TYPE DHT11
const char* MQTT_HOST = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;
const char* BIN_ID = "BIN-001";
const float BIN_DEPTH_CM = 30.0;
const float ALERT_LEVEL_PCT = 80.0;
const unsigned long SAMPLE_INTERVAL_MS = 5000;
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastSample = 0;
bool alertActive = false;

float readDistanceCm() {
  float values[5]; int count = 0;
  for (int i=0;i<5;i++) {
    digitalWrite(TRIG_PIN, LOW); delayMicroseconds(3);
    digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10); digitalWrite(TRIG_PIN, LOW);
    unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
    if (duration) { float cm=duration*0.0343f/2.0f; if(cm>=2.0f && cm<=BIN_DEPTH_CM+10) values[count++]=cm; }
    delay(30);
  }
  if (!count) return NAN;
  for(int i=0;i<count;i++) for(int j=i+1;j<count;j++) if(values[j]<values[i]) {float t=values[i];values[i]=values[j];values[j]=t;}
  return values[count/2];
}
void connectWifi(){if(WiFi.status()==WL_CONNECTED)return;WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);while(WiFi.status()!=WL_CONNECTED)delay(500);}
void connectMqtt(){while(!mqtt.connected()){String id=String("smartbin-")+BIN_ID+"-"+String((uint32_t)ESP.getEfuseMac(),HEX);if(mqtt.connect(id.c_str()))return;delay(2000);}}
void setup(){Serial.begin(115200);pinMode(TRIG_PIN,OUTPUT);pinMode(ECHO_PIN,INPUT);dht.begin();connectWifi();mqtt.setServer(MQTT_HOST,MQTT_PORT);}
void loop(){connectWifi();if(!mqtt.connected())connectMqtt();mqtt.loop();if(millis()-lastSample<SAMPLE_INTERVAL_MS)return;lastSample=millis();float distance=readDistanceCm();if(isnan(distance)){Serial.println("No valid echo; skipping sample");return;}float level=constrain((BIN_DEPTH_CM-distance)*100.0f/BIN_DEPTH_CM,0.0f,100.0f);float temp=dht.readTemperature(),hum=dht.readHumidity();char payload[220];
  snprintf(payload,sizeof(payload),"{\"bin_id\":\"%s\",\"distance_cm\":%.1f,\"level_pct\":%.1f,\"temperature_c\":%s,\"humidity_pct\":%s,\"rssi_dbm\":%d}",BIN_ID,distance,level,isnan(temp)?"null":String(temp,1).c_str(),isnan(hum)?"null":String(hum,1).c_str(),WiFi.RSSI());String base=String("smartbin/")+BIN_ID;mqtt.publish((base+"/data").c_str(),payload,true);
  bool now=level>=ALERT_LEVEL_PCT;if(now!=alertActive){alertActive=now;String message=String("{\"bin_id\":\"")+BIN_ID+"\",\"level_pct\":"+String(level,1)+",\"status\":\""+(now?"needs_pickup":"cleared")+"\"}";mqtt.publish((base+"/alert").c_str(),message.c_str(),true);}Serial.println(payload);
}
