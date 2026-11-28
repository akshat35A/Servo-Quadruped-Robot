#include <Servo.h>
Servo joints[8];
const byte pins[8]={2,3,4,5,6,7,8,9};
const int neutral[8]={90,90,90,90,90,90,90,90};
const int mirror[4]={1,-1,1,-1};
char mode='s';
unsigned long lastStep=0,lastCommand=0;
byte phase=0;
void pose(){
 for(byte leg=0;leg<4;leg++){
  bool diagonal=(leg==0||leg==3);
  bool swing=diagonal==(phase<2);
  int direction=(mode=='b')?-1:1;
  if(mode=='l'||mode=='r') direction=((leg%2==0)==(mode=='l'))?-1:1;
  int stride=(phase%2==0)?-12:12;
  int hip=mode=='s'?0:direction*stride*(swing?1:-1);
  int lift=mode=='s'?0:(swing?15:0);
  joints[2*leg].write(constrain(neutral[2*leg]+mirror[leg]*hip,65,115));
  joints[2*leg+1].write(constrain(neutral[2*leg+1]+mirror[leg]*lift,65,115));
 }
}
void setup(){
 Serial.begin(115200);
 for(byte i=0;i<8;i++) joints[i].attach(pins[i]);
 pose();
}
void loop(){
 if(Serial.available()){
  char c=Serial.read();
  if(c=='f'||c=='b'||c=='l'||c=='r'||c=='s'){mode=c;lastCommand=millis();}
 }
 if(millis()-lastCommand>1500) mode='s';
 if(millis()-lastStep>=250){lastStep=millis();phase=(phase+1)%4;pose();}
}
