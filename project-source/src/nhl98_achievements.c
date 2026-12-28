#include "nhl98_achievements.h"
#include "nhl98_achievement_state.h"
#include "rl_achievements.h"
#include "common_rtl.h"
#include "crc32.h"
#include "mod_runtime.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif
extern uint8_t g_ram[0x20000];
static Nhl98AchievementState state;
static int ready,scripted,mods_checked,diagnostics;
static unsigned diagnostic_frame;
void Nhl98AchievementsArguments(int argc,char **argv) {
  int i;for(i=1;i<argc;i++)if(!strcmp(argv[i],"--script"))scripted=1;
}
static uint32_t read_ram(uint32_t address,uint8_t *buffer,uint32_t count,void *ud) {
  (void)ud;
  if(address>=0x20000 || count>0x20000 - address)return 0;
  memcpy(buffer,g_ram+address,count);return count;
}
void Nhl98AchievementsInit(const uint8_t *rom,size_t size) {
  /* Standalone explicit-ROM startup can warn and continue on a different ROM.
     Never apply this game's achievement map to that unsupported image. */
  if(size!=2097152 || crc32_compute(rom,size)!=0x03cad2d2)return;
  mods_checked=0;diagnostics=getenv("NHL98_ACH_DIAGNOSTICS")!=NULL;diagnostic_frame=0;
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
  events=nhl98_achievement_step_full(&state,g_ram,0x20000,g_sram,(size_t)g_sram_size);
  if(diagnostics&&((++diagnostic_frame%60)==0||events))
    fprintf(stderr,"[nhl-ach] f=%u eligible=%u round_valid=%u round_start=%u slot=%u pending=%u team=%u sr_size=%d progress=%u phase=%u mode=%u events=%u\n",diagnostic_frame,state.eligible,state.round_valid,state.round_start,state.round_slot,state.playoff.active,state.playoff.team,g_sram_size,g_sram&&g_sram_size>=0x4000?g_sram[0x1e8e]:999,g_ram[0x1870],g_ram[0x187f],events);
  if(events&NHL98_FIRST_GOAL)rl_ach_event("nhl98_first_goal");
  if(events&NHL98_FIRST_WIN)rl_ach_event("nhl98_first_win");
  if(events&NHL98_SHUTOUT)rl_ach_event("nhl98_shutout_win");
  if(events&NHL98_HAT_TRICK)rl_ach_event("nhl98_hat_trick");
  if(events&NHL98_POWER_PLAY)rl_ach_event("nhl98_power_play_goal");
  if(events&NHL98_SHORT_HANDED)rl_ach_event("nhl98_short_handed_goal");
  if(events&NHL98_FAIR_PLAY)rl_ach_event("nhl98_fair_play_win");
  if(events&NHL98_ROUND_1)rl_ach_event("nhl98_playoff_round_1");
  if(events&NHL98_ROUND_2)rl_ach_event("nhl98_playoff_round_2");
  if(events&NHL98_ROUND_3)rl_ach_event("nhl98_playoff_round_3");
  if(events&NHL98_CUP)rl_ach_event("nhl98_stanley_cup");
}
void Nhl98AchievementsShutdown(void){if(ready)rl_ach_shutdown();ready=0;}
