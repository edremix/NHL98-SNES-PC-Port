#include "nhl98_achievement_state.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static uint8_t ram[0x20000],sram[0x8000];static Nhl98AchievementState state;static unsigned checks;
static void set(unsigned a,unsigned v){ram[a]=(uint8_t)v;ram[a+1]=(uint8_t)(v>>8);}
static unsigned frame(void){return nhl98_achievement_step_full(&state,ram,sizeof(ram),sram,sizeof(sram));}
static void expect(unsigned want,const char *label){unsigned got=frame();checks++;if(got!=want){fprintf(stderr,"FAIL %s: %u != %u\n",label,got,want);exit(1);}}
static void setup(unsigned human){unsigned i;memset(ram,0,sizeof(ram));memset(sram,0,sizeof(sram));nhl98_achievement_reset(&state,0);
 set(0x1870,11);set(0x17f0,6);set(0x17f2,10);set(0x17da,600);set(0x112a,600);
 for(i=0;i<5;i++)set(0x17dc + 2*i,3);set(0x17dc,human);
}
static void periods(void){set(0x1128,1);expect(0,"second period is not a win");set(0x1128,2);expect(0,"third period is not a win");}
static void final(unsigned result){set(0x1128,4);set(0x10ce,0x40);expect(result,"final result");expect(0,"final result not repeated");}
int main(int argc,char **argv){
 setup(1);expect(0,"fresh start");set(0x12d0,1);expect(0,"CPU goal excluded");set(0x12ce,1);expect(1,"home human goal");expect(0,"goal not repeated");
 set(0x12ce,2);expect(0,"second goal not repeated");periods();final(2);
 setup(2);expect(0,"away start");set(0x12ce,1);expect(0,"home CPU goal excluded");set(0x12d0,1);expect(1,"away human goal");periods();final(0);
 setup(2);expect(0,"shutout start");set(0x12d0,1);expect(1,"away goal");periods();final(2|4);
 setup(1);expect(0,"home shutout start");set(0x12ce,1);expect(1,"home goal");periods();set(0x1128,3);expect(0,"overtime not final");final(2|4);
 setup(1);expect(0,"draw start");periods();final(0);
 setup(1);expect(0,"loss start");set(0x12d0,1);expect(0,"loss CPU goal");periods();final(0);
 setup(1);set(0x12ce,5);set(0x1128,4);set(0x10ce,0x40);expect(0,"loaded winning result is not an event");expect(0,"loaded result remains quiet");
 setup(1);expect(0,"before load");nhl98_achievement_reset(&state,1);set(0x12ce,2);expect(0,"loaded score is baseline");periods();final(0);
 setup(1);set(0x112a,400);expect(0,"mid-match attach baseline");set(0x12ce,1);expect(1,"new goal after attaching");periods();final(0);
 setup(1);set(0x17de,2);expect(0,"human versus human excluded");set(0x12ce,1);expect(0,"PvP goal excluded");periods();final(0);
 setup(3);expect(0,"CPU demo excluded");set(0x12ce,1);expect(0,"CPU demo goal excluded");periods();final(0);
 setup(1);set(0x187f,1);expect(0,"shootout/skills excluded");set(0x12ce,1);expect(0,"unsupported mode goal excluded");periods();final(0);
 setup(1);expect(0,"roster baseline");set(0x17dc,2);set(0x12d0,1);expect(0,"seat switch does not inherit score");periods();final(0);
 setup(1);expect(0,"score corruption baseline");set(0x12ce,6);expect(0,"score jump is not a goal");periods();final(0);
 setup(1);expect(0,"period jump baseline");set(0x1128,2);expect(0,"skipped period disarms win");set(0x12ce,1);expect(1,"later actual delta goal");final(0);
 setup(1);expect(0,"late conceded baseline");set(0x12ce,1);expect(1,"early goal");periods();set(0x12d0,1);expect(0,"late equalizer");final(0);
 setup(1);expect(0,"loaded at opening faceoff baseline");nhl98_achievement_reset(&state,1);expect(0,"loaded opening blocked");set(0x12ce,1);expect(1,"fresh goal after loaded baseline");periods();final(0);
 setup(1);set(0x17f0,26);expect(0,"hidden cheat team excluded");set(0x12ce,1);expect(0,"hidden team goal excluded");
 setup(1);expect(0,"rematch first start");set(0x12ce,1);expect(1,"rematch first goal");periods();final(6);
 set(0x12ce,0);set(0x1128,0);set(0x112a,600);set(0x10ce,0);expect(0,"rematch rearmed");set(0x12ce,1);expect(1,"rematch new goal");periods();final(6);
 setup(1);expect(0,"invalid frame baseline");if(nhl98_achievement_step(&state,ram,1)!=0)return 1;
 setup(1);set(0x17da,0);set(0x17dc,0);expect(0,"match phase selected before initialization");set(0x17da,600);set(0x17dc,1);expect(0,"initialized opening can arm");set(0x12ce,1);expect(1,"initialized match goal");periods();final(6);
 setup(1);expect(0,"delayed end flag baseline");set(0x12ce,1);expect(1,"delayed end flag goal");periods();set(0x1128,4);expect(0,"period four is not final until flag arrives");set(0x10ce,0x40);expect(6,"delayed final flag confirms win");expect(0,"delayed final once only");

 /* Goal records arrive after the scoreboard; do not infer strength from
    stale player counts, offside/icing statistics, or an unfinished record. */
 for(unsigned side=0;side<2;side++)for(unsigned strength=1;strength<=3;strength++){
  unsigned own=0x12ce + side*2;setup(side+1);set(0x1887,1);ram[0x1436 + side*26]=2;expect(0,"new strength baseline");
  set(own,1);expect(1,"scoreboard goal before record");expect(0,"no record yet means no extra award");
  set(0x20e8,6);ram[0x20ec]=(uint8_t)((side?128:0)|strength);ram[0x20ed]=0;ram[0x20ee]=255;ram[0x20ef]=255;ram[0x1436 + side*26]=3;
  expect(0,"new record must settle");expect(8|(strength==3?16:strength==1?32:0),"official goal record strength and third player goal");expect(0,"same record never repeats");
 }
 setup(1);set(0x1887,1);expect(0,"CPU strength baseline");set(0x12d0,1);expect(0,"CPU goal");set(0x20e8,6);ram[0x20ec]=131;expect(0,"CPU power play excluded");
 setup(1);expect(0,"penalties disabled baseline");set(0x12ce,1);expect(1,"normal goal remains valid");set(0x20e8,6);ram[0x20ec]=3;expect(0,"no PP award with penalties off");
 setup(1);set(0x1887,1);set(0x12ce,3);ram[0x1436]=3;set(0x20e8,18);ram[0x20f8]=3;nhl98_achievement_reset(&state,1);expect(0,"loaded hat trick and power play do not unlock");expect(0,"loaded record still quiet");
 setup(1);set(0x1887,1);expect(0,"wrong-side record baseline");set(0x12ce,1);expect(1,"own scoreboard increment");set(0x20e8,6);ram[0x20ec]=131;expect(0,"opponent goal metadata cannot qualify");
 setup(1);set(0x1887,1);expect(0,"corrupt record baseline");set(0x12ce,1);expect(1,"own new goal");set(0x20e8,7);expect(0,"misaligned record rejected");
 setup(2);set(0x1887,1);expect(0,"fair start");set(0x12d0,1);expect(1,"fair goal");periods();final(2|4|64);
 setup(1);set(0x1887,1);expect(0,"penalty incurred baseline");set(0x12ce,1);expect(1,"penalized goal");set(0x128a,1);expect(0,"penalty disqualifies fair play");set(0x128a,0);expect(0,"clearing penalty does not restore fair play");periods();final(6);
 setup(1);set(0x1887,1);expect(0,"rules change baseline");set(0x12ce,1);expect(1,"rules change goal");set(0x1887,0);expect(0,"penalties disabled mid match");set(0x1887,1);expect(0,"re-enabling cannot restore credit");periods();final(6);
 for(unsigned round=0;round<4;round++)for(unsigned slot=0;slot<2;slot++){
  unsigned off=slot*0x2000;setup(1);set(0x1870,3);set(0x187f,3);set(0x2024,slot);
  for(unsigned i=0;i<16;i++)sram[off+0x1bbd + i]=(uint8_t)i;
  sram[off+0x1e8d + 6]=(uint8_t)round;expect(0,"playoff opening baseline");set(0x12ce,1);expect(1,"playoff live goal");periods();final(6);
  expect(0,"one game is not a series clinch");set(0x1870,0);expect(0,"waiting in playoff result menu");
  set(0x187f,2);expect(0,"temporary guest mode transition preserves pending clinch");set(0x187f,3);sram[off+0x1e8d + 6]++;expect(128u<<round,"actual human series counter increment");expect(0,"clinch once only");
 }
 setup(1);set(0x1870,3);set(0x187f,3);for(unsigned i=0;i<16;i++)sram[0x1bbd + i]=(uint8_t)i;
 expect(0,"jumped series baseline");set(0x12ce,1);expect(1,"jumped series goal");periods();final(6);sram[0x1e8d + 6]=2;expect(0,"multiple series jump rejected");
 setup(1);set(0x1870,3);set(0x187f,3);for(unsigned i=0;i<16;i++)sram[0x1bbd + i]=(uint8_t)i;
 expect(0,"loaded playoff baseline");nhl98_achievement_reset(&state,1);set(0x1128,4);set(0x12ce,5);set(0x10ce,0x40);sram[0x1e8d + 6]=4;expect(0,"loaded cup result rejected");
 setup(1);set(0x1870,3);set(0x187f,3);expect(0,"invalid playoff roster baseline");set(0x12ce,1);expect(1,"goal remains valid without series table");periods();final(6);sram[0x1e8d]=1;expect(0,"invalid series table never unlocks a round");

 for(unsigned side=0;side<2;side++)for(unsigned wins=0;wins<4;wins++){
  setup(side+1);set(0x1870,3);set(0x187f,3);sram[0x3ec7]=1;
  for(unsigned i=0;i<16;i++)sram[0x1bbd+i]=(uint8_t)i;
  set(0x2bf0,0x7c74);set(0x17c76,10);set(0x17c78,6);set(0x17cac,0);
  sram[0x1e7e]=(uint8_t)(wins<<(side?4:0));expect(0,"best-of-seven starting wins");
  set(0x12ce + side*2,1);expect(1,"best-of-seven new goal");periods();final(6);
  sram[0x1e8d+(side?10:6)]=1;expect(wins==3?128:0,"only fourth win can arm a series clinch");
 }
 /* Real WRAM captures from a running game: no awards from simply attaching,
    or loading its old completed result. Supply private files, never ship them. */
 for(int i=1;i<argc;i++){
  FILE *f=fopen(argv[i],"rb");if(!f)return 2;size_t n=fread(ram,1,sizeof(ram),f);fclose(f);if(n!=sizeof(ram))return 2;
  nhl98_achievement_reset(&state,1);expect(0,"captured WRAM attach does not unlock");expect(0,"unchanged capture does not unlock");
 }
 printf("PASS %u achievement checks\n",checks);return 0;
}
