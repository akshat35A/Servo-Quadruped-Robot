#include "gait.h"
JointPose gait_pose(Motion mode,uint8_t leg,uint16_t phase){
 if(mode==STOP)return {0,0};
 unsigned p=(phase+((leg==0||leg==3)?0:500))%1000;
 int dir=mode==REVERSE?-1:1;
 if(mode==LEFT||mode==RIGHT)dir=((leg%2==0)==(mode==LEFT))?-1:1;
 int hip,knee;
 if(p<400){hip=-15+30*(int)p/400;knee=p<200?20*(int)p/200:20*(400-(int)p)/200;}
 else{hip=15-30*((int)p-400)/600;knee=0;}
 return {(int16_t)(dir*hip),(int16_t)knee};
}
