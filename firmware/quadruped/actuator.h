#pragma once
#include <Servo.h>
class ActuatorBank {
 Servo servo[8]; int current[8];
 public:
 void begin();
 void set(unsigned joint,int offset);
};
