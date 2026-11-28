#pragma once
#include <stdint.h>
enum Motion { STOP, FORWARD, REVERSE, LEFT, RIGHT };
struct JointPose { int16_t hip,knee; };
JointPose gait_pose(Motion mode,uint8_t leg,uint16_t phase);
