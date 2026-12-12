#include "nhl98_achievement_state.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static uint8_t ram[0x20000];static Nhl98AchievementState state;static unsigned checks;
static void set(unsigned a,unsigned v){ram[a]=(uint8_t)v;ram[a+1]=(uint8_t)(v>>8);}
static unsigned frame(void){return nhl98_achievement_step(&state,ram,sizeof(ram));}
static void expect(unsigned want,const char *label){unsigned got=frame();checks++;if(got!=want){fprintf(stderr,"FAIL %s: %u != %u\n",label,got,want);exit(1);}}
static void setup(unsigned human){unsigned i;memset(ram,0,sizeof(ram));nhl98_achievement_reset(&state,0);
 set(0x1870,11);set(0x17f0,6);set(0x17f2,10);set(0x17da,600);set(0x112a,600);
 for(i=0;i<5;i++)set(0x17dc+2*i,3);set(0x17dc,human);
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
 /* Real WRAM captures from a running game: no awards from simply attaching,
    or loading its old completed result. Supply private files, never ship them. */
 for(int i=1;i<argc;i++){
  FILE *f=fopen(argv[i],"rb");if(!f)return 2;size_t n=fread(ram,1,sizeof(ram),f);fclose(f);if(n!=sizeof(ram))return 2;
  nhl98_achievement_reset(&state,1);expect(0,"captured WRAM attach does not unlock");expect(0,"unchanged capture does not unlock");
 }
 printf("PASS %u achievement checks\n",checks);return 0;
}
