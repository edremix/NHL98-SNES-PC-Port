#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "desktop/pixel_scale.h"
int main(void){
 uint32_t single[2]={0x123456,0xdeadbeef},guard[20];
 for(int i=0;i<20;i++)guard[i]=0xcafebabe;
 snes_pixel_scale3x(single,1,1,2,guard+2,5);
 for(int i=0;i<20;i++){
  int written=(i>=2&&i<=4)||(i>=7&&i<=9)||(i>=12&&i<=14);
  assert(guard[i]==(written?0x123456:0xcafebabe));
 }
 uint32_t diagonal[9]={1,1,0,1,0,0,0,0,0},scaled[81];
 snes_pixel_scale3x(diagonal,3,3,3,scaled,9);
 assert(scaled[3*9+3]==1); /* diagonal corner differs from plain repetition */
 assert(scaled[4*9+4]==0); /* authentic centre pixel is retained */
 uint32_t random=1975;
 for(int trial=0;trial<100;trial++){
  uint32_t in[35],out[315];
  for(int i=0;i<35;i++){random=random*1664525u+1013904223u;in[i]=(random>>28)&7u;}
  snes_pixel_scale3x(in,7,5,7,out,21);
  for(int y=0;y<5;y++)for(int x=0;x<7;x++)assert(out[(y*3+1)*21+x*3+1]==in[y*7+x]);
  for(int i=0;i<315;i++)assert(out[i]<8); /* no new colours or blur */
 }
 puts("PASS: border/stride guards, diagonal smoothing, centre preservation, palette preservation.");
}
