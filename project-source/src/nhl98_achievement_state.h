#ifndef NHL98_ACHIEVEMENT_STATE_H
#define NHL98_ACHIEVEMENT_STATE_H
#include <stdint.h>
#include <stddef.h>
enum { NHL98_FIRST_GOAL=1, NHL98_FIRST_WIN=2, NHL98_SHUTOUT=4,
 NHL98_HAT_TRICK=8,NHL98_POWER_PLAY=16,NHL98_SHORT_HANDED=32,NHL98_FAIR_PLAY=64,
 NHL98_ROUND_1=128,NHL98_ROUND_2=256,NHL98_ROUND_3=512,NHL98_CUP=1024 };
typedef struct Nhl98PlayoffPending {
 unsigned active,team,before,slot,fingerprint;
} Nhl98PlayoffPending;
typedef struct Nhl98AchievementState {
 unsigned have_previous,eligible,goal_sent,finished,blocked;
 unsigned side,period,score[2],teams[2],roster[5],mode;
 unsigned fair_clean,round_start,round_valid,clinch_possible,round_slot,round_fingerprint;
 unsigned goal_pending,goal_age,record_before,record_count,record_stable,player_goals[26],goal_players[26];
 uint8_t last_record[6],goal_record_before[6],candidate_record[6];
 Nhl98PlayoffPending playoff;
} Nhl98AchievementState;
void nhl98_achievement_reset(Nhl98AchievementState *s,int loaded_state);
unsigned nhl98_achievement_step(Nhl98AchievementState *s,const uint8_t *ram,size_t size);
unsigned nhl98_achievement_step_full(Nhl98AchievementState *s,const uint8_t *ram,size_t size,const uint8_t *sram,size_t sram_size);
#endif
