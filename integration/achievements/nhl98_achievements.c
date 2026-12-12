#include "nhl98_achievements.h"
#include "nhl98_achievement_state.h"
#include "rl_achievements.h"
#include "common_rtl.h"
#include "crc32.h"
#include "mod_runtime.h"
#include <string.h>
#include <stdlib.h>
#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif
extern uint8_t g_ram[0x20000];
static Nhl98AchievementState state;
static int ready,scripted,mods_checked;
void Nhl98AchievementsArguments(int argc,char **argv) {
  int i;for(i=1;i<argc;i++)if(!strcmp(argv[i],"--script"))scripted=1;
}
static uint32_t read_ram(uint32_t address,uint8_t *buffer,uint32_t count,void *ud) {
  (void)ud;
  if(address>=0x20000 || count>0x20000-address)return 0;
  memcpy(buffer,g_ram+address,count);return count;
}
void Nhl98AchievementsInit(const uint8_t *rom,size_t size) {
  /* Standalone explicit-ROM startup can warn and continue on a different ROM.
     Never apply this game's achievement map to that unsupported image. */
  if(size!=2097152 || crc32_compute(rom,size)!=0x03cad2d2)return;
  mods_checked=0;
  nhl98_achievement_reset(&state,0);
  rl_ach_set_info("nhl98-snes-pc-port",SNES_GAME_VERSION);
  rl_ach_init("snes",read_ram,NULL);ready=1;
  if(scripted)rl_ach_casual("input_script");
}
void Nhl98AchievementsStateLoaded(void) {
  /* Run-ahead/rollback restores speculative frames, not a player save load. */
  if(RtlIsRollbackLoad())return;
  nhl98_achievement_reset(&state,1);
  if(ready){rl_ach_save_loaded();rl_ach_casual("save_state");}
}
void Nhl98AchievementsFrame(void) {
  unsigned events;char mods[32]={0};
  if(!ready)return;
  if(!mods_checked){
    mods_checked=1;
    snes_mod_runtime_effective_set_c(mods,sizeof(mods));
    if(strcmp(mods,"(none)\n")!=0)rl_ach_casual("mods");
  }
  rl_ach_frame();
  events=nhl98_achievement_step(&state,g_ram,0x20000);
  if(events&NHL98_FIRST_GOAL)rl_ach_event("nhl98_first_goal");
  if(events&NHL98_FIRST_WIN)rl_ach_event("nhl98_first_win");
  if(events&NHL98_SHUTOUT)rl_ach_event("nhl98_shutout_win");
}
void Nhl98AchievementsShutdown(void){if(ready)rl_ach_shutdown();ready=0;}
