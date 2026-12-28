#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "snes/dsp.h"
void RtlApuLock(void) {}
void RtlApuUnlock(void) {}
int snes_frame_counter;
static uint8_t ram[65536];
static void ticks(Dsp*d){for(int i=0;i<4;i++)dsp_cycle(d);}
int main(void){
 Dsp*d=dsp_init(ram);
 for(unsigned ch=0;ch<8;ch++){
  uint8_t mask=(uint8_t)(1u<<ch);
  dsp_reset(d);dsp_write(d,0x6c,0x20);dsp_write(d,0x5c,0);
  assert(dsp_read(d,0x7c)==255);
  dsp_write(d,0x4c,mask);ticks(d);
  assert(dsp_read(d,0x7c)==(uint8_t)~mask);
  dsp_reset(d);dsp_write(d,0x6c,0x20);dsp_write(d,0x5c,mask);
  dsp_write(d,0x4c,mask);ticks(d);
  assert(dsp_read(d,0x7c)==255);
  dsp_write(d,0x5c,0);ticks(d);
  assert(dsp_read(d,0x7c)==(uint8_t)~mask);
 }
 dsp_reset(d);dsp_write(d,0x7c,0x7f);assert(dsp_read(d,0x7c)==0);
 dsp_free(d);puts("PASS: all 8 KON ENDX clears, other bits preserved, KOFF priority, pending KON, ENDX software clear.");
}
