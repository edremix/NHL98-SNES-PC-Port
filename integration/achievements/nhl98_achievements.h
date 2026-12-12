#ifndef NHL98_ACHIEVEMENTS_H
#define NHL98_ACHIEVEMENTS_H
#include <stddef.h>
#include <stdint.h>
void Nhl98AchievementsInit(const uint8_t *rom,size_t size);
void Nhl98AchievementsFrame(void);
void Nhl98AchievementsStateLoaded(void);
void Nhl98AchievementsShutdown(void);
void Nhl98AchievementsArguments(int argc,char **argv);
#endif
