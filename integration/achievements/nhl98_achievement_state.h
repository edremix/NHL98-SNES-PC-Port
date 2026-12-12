#ifndef NHL98_ACHIEVEMENT_STATE_H
#define NHL98_ACHIEVEMENT_STATE_H
#include <stdint.h>
#include <stddef.h>
enum { NHL98_FIRST_GOAL=1, NHL98_FIRST_WIN=2, NHL98_SHUTOUT=4 };
typedef struct Nhl98AchievementState {
  unsigned have_previous, eligible, goal_sent, finished, blocked;
  unsigned side, period, score[2], teams[2], roster[5];
} Nhl98AchievementState;
void nhl98_achievement_reset(Nhl98AchievementState *s, int loaded_state);
/* Read-only observer. Returns event bits for this completed frame only. */
unsigned nhl98_achievement_step(Nhl98AchievementState *s, const uint8_t *ram, size_t size);
#endif
