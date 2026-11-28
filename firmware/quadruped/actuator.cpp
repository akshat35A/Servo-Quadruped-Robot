#include "actuator.h"
#include "config.h"
void ActuatorBank::begin(){
 for(unsigned i=0;i<8;i++){current[i]=NEUTRAL[i];servo[i].attach(PINS[i]);servo[i].write(current[i]);}
}
void ActuatorBank::set(unsigned i,int offset){
 if(i>=8)return;
 int target=constrain(NEUTRAL[i]+SIGN[i]*offset,65,115);
 current[i]+=constrain(target-current[i],-3,3);
 servo[i].write(current[i]);
}
