#include "gait.h"
#include <cassert>
int main(){
 for(int m=STOP;m<=RIGHT;m++)for(int l=0;l<4;l++)for(int p=0;p<1000;p++){
 auto j=gait_pose((Motion)m,l,p);
 assert(j.hip>=-15&&j.hip<=15&&j.knee>=0&&j.knee<=20);
 if(m==STOP)assert(j.hip==0&&j.knee==0);
 }
 auto a=gait_pose(FORWARD,0,100),b=gait_pose(REVERSE,0,100);
 assert(a.hip==-b.hip);
}
