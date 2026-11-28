#include "gait.h"
#include "actuator.h"
#include "config.h"
ActuatorBank bank;
Motion mode=STOP;
unsigned long lastFrame=0,lastCommand=0,epoch=0;
void setup(){Serial.begin(115200);bank.begin();epoch=millis();}
void loop(){
 unsigned long now=millis();
 while(Serial.available()){
  char c=Serial.read(); Motion next=mode;
  switch(c){case 'f':next=FORWARD;break;case 'b':next=REVERSE;break;case 'l':next=LEFT;break;case 'r':next=RIGHT;break;case 's':next=STOP;break;default:continue;}
  if(next!=mode)epoch=now;
  mode=next;lastCommand=now;
 }
 if(now-lastCommand>TIMEOUT_MS)mode=STOP;
 if(now-lastFrame>=FRAME_MS){
  lastFrame=now;
  uint16_t phase=(now-epoch)%CYCLE_MS*1000UL/CYCLE_MS;
  for(unsigned leg=0;leg<4;leg++){JointPose p=gait_pose(mode,leg,phase);bank.set(2*leg,p.hip);bank.set(2*leg+1,p.knee);}
 }
}
