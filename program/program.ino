#include "BluetoothSerial.h"
String device_name = "ESP32-BT-Slave";
BluetoothSerial BTserial;
//déclaration générale
int mic = A0;
//déclaration bpm
int bpm_min_value = 700;
int bpm_max_value = 1000;
int counter = 0;
int interval = 5000;
unsigned long precedent_int = 0;
String reponse = "b:" ;
void setup() {
  BTserial.begin(9600);
  Serial.begin(9600);
}
void loop() {
  bpm();
  
}
void bpm() {
  unsigned long begin_int = millis();
  counter = 0;
  while ((begin_int-precedent_int) < interval)
    {
    begin_int = millis();
    if (analogRead(mic) > bpm_min_value && analogRead(mic) < bpm_max_value)
    {
      counter++;
      delay(300);
    }
  }
  precedent_int = millis();
  Serial.println(reponse+counter*(60000/interval));
  BTserial.println(reponse+counter*(60000/interval));
}
