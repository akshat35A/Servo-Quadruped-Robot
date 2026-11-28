#pragma once
#include <stdint.h>
static const uint8_t PINS[8]={2,3,4,5,6,7,8,9};
static const int NEUTRAL[8]={90,90,90,90,90,90,90,90};
static const int SIGN[8]={1,1,-1,-1,1,1,-1,-1};
static const unsigned FRAME_MS=20,CYCLE_MS=1200,TIMEOUT_MS=1500;
