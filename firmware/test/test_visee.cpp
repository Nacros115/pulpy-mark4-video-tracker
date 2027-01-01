#include "../pulpy_tracker_servo/tracker_core.h"
#include <cstdio>
#include <cstdlib>
int fails=0; void ok(const char*n,bool b){printf("%s %s\n",b?"OK  ":"FAIL",n);fails+=!b;}
bool nr(float a,float b){return fabsf(a-b)<0.1f;}
int main(){Aim c{0,90};Attitude a;
 Aim r=solveAim(targetInBody(0,100,100,a),0,{0,40}); ok("nord, 45 bas",nr(r.pan,0)&&nr(r.tilt,45));
 r=solveAim(targetInBody(60,100,0,a),0,{0,10}); ok("droite +60",nr(r.pan,60)&&nr(r.tilt,0));
 r=solveAim(targetInBody(180,100,100,a),0,{0,140}); ok("derriere -> tilt 135",nr(r.pan,0)&&nr(r.tilt,135));
 a.pitchDown=20; r=solveAim(targetInBody(0,100,0,a),0,{0,0}); ok("nez bas 20 -> cible plus haut, butee -10",nr(r.tilt,-10));
 a.pitchDown=-20; r=solveAim(targetInBody(0,100,0,a),0,{0,0}); ok("nez haut 20 -> tilt 20",nr(r.tilt,20));
 a=Attitude{30,0,0}; r=solveAim(targetInBody(90,100,0,a),0,{80,0}); ok("roulis droite 30, cible droite -> plus haut, butee",nr(r.tilt,-10));
 a=Attitude{30,0,0}; Vec v=targetInBody(270,100,0,a); ok("roulis droite, cible gauche -> vers le bas",v.z>0&&v.y<0);
 a=Attitude{0,0,90}; r=solveAim(targetInBody(90,100,50,a),180,{0,150}); ok("montage 180",nr(r.pan,0)&&nr(r.tilt,180-26.565f));
 // reconstruction : toute direction sous l'horizon est atteinte
 float worst=0; srand(1); for(int i=0;i<200000;i++){a={rand()%61-30.f,rand()%61-30.f,(float)(rand()%360)};
  Vec q=targetInBody(rand()%360,1+rand()%500,rand()%200,a); float n=sqrtf(q.x*q.x+q.y*q.y+q.z*q.z); if(q.z/n<-0.17f)continue;
  r=solveAim(q,0,c);c=r;float p=r.pan/DEG,t=r.tilt/DEG;float d=(cosf(t)*cosf(p)*q.x+cosf(t)*sinf(p)*q.y+sinf(t)*q.z)/n;
  float e=acosf(clampf(d,-1,1))*DEG; if(e>worst)worst=e;
  if(r.pan<-90||r.pan>90||r.tilt<-10||r.tilt>190)fails++;}
 printf("erreur max %.3f deg\n",worst); ok("erreur <= 8 deg, sous l horizon",worst<8.2f);
 MspParser m; uint8_t f[]={'$','M','>',5,107,0x2c,1,90,0,1,0}; uint8_t s=0;for(int i=3;i<10;i++)s^=f[i];f[10]=s; bool g=false;for(uint8_t b:f)g=m.feed(b);
 ok("trame COMP_GPS 300 m / 90 deg",g&&m.u16(0)==300&&m.s16(2)==90); f[10]^=1; g=false;for(uint8_t b:f)g|=m.feed(b); ok("somme fausse rejetee",!g);
 return fails;}
