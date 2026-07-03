/*
 Professional Flood Monitoring System for ESP32-S3
 Single-file edition
 Features:
 - Dual HC-SR04
 - OLED SSD1306
 - ESP32Servo
 - Blynk
 - WiFi auto reconnect
 - Median filtering
 - Flood levels
 - Relay
 - Buzzer
 - Barrier
*/

#define BLYNK_TEMPLATE_ID "TMPL3EBgKkTbk"
#define BLYNK_TEMPLATE_NAME "Flood Monitoring"
#define BLYNK_AUTH_TOKEN "REPLACE_WITH_TOKEN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

const char* ssid="YOUR_WIFI";
const char* pass="YOUR_PASSWORD";

#define TRIG_A 26
#define ECHO_A 25
#define TRIG_B 14
#define ECHO_B 27
#define SERVO_PIN 13
#define BUZZER_PIN 12
#define MOISTURE_PIN 33
#define RELAY_PIN 32

#define SDA_PIN 21
#define SCL_PIN 22

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire,-1);

Servo barrier;

enum FloodLevel{SAFE,WARNING,DANGER,CRITICAL};

bool barrierState=false,buzz=false;
unsigned long tRead=0,tBuzz=0;

float readDistance(uint8_t trig,uint8_t echo){
  long v[5];
  for(int i=0;i<5;i++){
    digitalWrite(trig,LOW); delayMicroseconds(2);
    digitalWrite(trig,HIGH); delayMicroseconds(10);
    digitalWrite(trig,LOW);
    long p=pulseIn(echo,HIGH,30000);
    if(p==0)p=30000;
    v[i]=p;
    delay(5);
  }
  for(int i=0;i<4;i++)
    for(int j=i+1;j<5;j++)
      if(v[j]<v[i]){long t=v[i];v[i]=v[j];v[j]=t;}
  return (v[2]*0.0343)/2.0;
}

FloodLevel getLevel(float a,float b){
  float d=min(a,b);
  if(d>20)return SAFE;
  if(d>12)return WARNING;
  if(d>7)return DANGER;
  return CRITICAL;
}

void updateDisplay(float a,float b,bool moist,FloodLevel l){
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);
  display.println("Flood Monitoring");
  display.print("A: ");display.print(a,1);display.println(" cm");
  display.print("B: ");display.print(b,1);display.println(" cm");
  display.print("Moisture: ");display.println(moist?"YES":"NO");
  display.print("Barrier: ");display.println(barrierState?"DEPLOYED":"READY");
  display.print("Level: ");
  switch(l){
    case SAFE: display.println("SAFE");break;
    case WARNING: display.println("WARNING");break;
    case DANGER: display.println("DANGER");break;
    case CRITICAL: display.println("CRITICAL");break;
  }
  display.display();
}

void reconnect(){
  if(WiFi.status()!=WL_CONNECTED){
    WiFi.begin(ssid,pass);
    unsigned long s=millis();
    while(WiFi.status()!=WL_CONNECTED && millis()-s<10000) delay(250);
  }
  if(WiFi.status()==WL_CONNECTED && !Blynk.connected()) Blynk.connect();
}

void setup(){
  Serial.begin(115200);
  pinMode(TRIG_A,OUTPUT); pinMode(ECHO_A,INPUT);
  pinMode(TRIG_B,OUTPUT); pinMode(ECHO_B,INPUT);
  pinMode(BUZZER_PIN,OUTPUT);
  pinMode(RELAY_PIN,OUTPUT);
  pinMode(MOISTURE_PIN,INPUT);

  Wire.begin(SDA_PIN,SCL_PIN);
  display.begin(SSD1306_SWITCHCAPVCC,0x3C);

  ESP32PWM::allocateTimer(0);
  barrier.setPeriodHertz(50);
  barrier.attach(SERVO_PIN,500,2400);
  barrier.write(0);

  WiFi.begin(ssid,pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
}

void loop(){
  reconnect();
  Blynk.run();

  if(millis()-tRead<500) return;
  tRead=millis();

  float A=readDistance(TRIG_A,ECHO_A);
  float B=readDistance(TRIG_B,ECHO_B);
  bool moisture=digitalRead(MOISTURE_PIN)==LOW;

  FloodLevel level=getLevel(A,B);

  bool deploy=(level>=DANGER);

  if(deploy!=barrierState){
    barrierState=deploy;
    barrier.write(deploy?90:0);
  }

  digitalWrite(RELAY_PIN,(deploy && moisture));

  if(level>=DANGER){
    if(millis()-tBuzz>250){
      tBuzz=millis();
      buzz=!buzz;
      digitalWrite(BUZZER_PIN,buzz);
    }
  }else{
    buzz=false;
    digitalWrite(BUZZER_PIN,LOW);
  }

  updateDisplay(A,B,moisture,level);

  if(Blynk.connected()){
    Blynk.virtualWrite(V0,A);
    Blynk.virtualWrite(V1,B);
    Blynk.virtualWrite(V2,moisture);
    Blynk.virtualWrite(V3,barrierState);
    Blynk.virtualWrite(V4,(int)level);
  }

  Serial.printf("A %.1f  B %.1f  Moist %d  Level %d  Barrier %d\n",
      A,B,moisture,level,barrierState);
}
