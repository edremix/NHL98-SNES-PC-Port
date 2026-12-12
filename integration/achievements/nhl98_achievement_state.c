#include "nhl98_achievement_state.h"
#include <string.h>
static unsigned word(const uint8_t *r, unsigned a) { return r[a] | ((unsigned)r[a+1]<<8); }
void nhl98_achievement_reset(Nhl98AchievementState *s, int loaded_state) {
  memset(s,0,sizeof(*s)); s->blocked=loaded_state!=0;
}
unsigned nhl98_achievement_step(Nhl98AchievementState *s, const uint8_t *r, size_t n) {
  unsigned score[2],teams[2],roster[5],human[2]={0,0},period,time,duration,side,i,result=0;
  if (!r || n!=0x20000) { nhl98_achievement_reset(s,1); return 0; }
  /* USA CRC32 03cad2d2. Exhibition only: exclude demos, skills/shootouts and
     season simulations. Normal NHL teams only; no hidden all-star cheat teams. */
  if (word(r,0x1870)!=11 || word(r,0x187f)!=0) {
    nhl98_achievement_reset(s,0); return 0;
  }
  score[0]=word(r,0x12ce); score[1]=word(r,0x12d0);
  teams[0]=word(r,0x17f0); teams[1]=word(r,0x17f2);
  period=word(r,0x1128);time=word(r,0x112a);duration=word(r,0x17da);
  for (i=0;i<5;i++) {
    roster[i]=word(r,0x17dc+i*2);
    if (roster[i]==1)human[0]++;
    else if(roster[i]==2)human[1]++;
    else if(roster[i]>3) { nhl98_achievement_reset(s,s->blocked||s->have_previous);return 0; }
  }
  if ((human[0]!=0)==(human[1]!=0) || teams[0]>=26 || teams[1]>=26 || teams[0]==teams[1]
      || period>4 || score[0]>99 || score[1]>99 || duration==0 || duration>1200 || time>1200) {
    /* During boot, the match phase is selected before its RAM is initialized.
       Do not confuse those incomplete frames with a mid-match discontinuity. */
    nhl98_achievement_reset(s,s->blocked||s->have_previous); return 0;
  }
  side=human[0]?0:1;
  if (s->have_previous && (s->side!=side || memcmp(s->teams,teams,sizeof(teams))
      || memcmp(s->roster,roster,sizeof(roster)))) {
    /* Changing seats/teams during a game cannot transfer an existing win. */
    nhl98_achievement_reset(s,1);
  }
  if (s->have_previous && s->finished && period==0 && score[0]==0 && score[1]==0) {
    nhl98_achievement_reset(s,0); /* a rematch, not the previous result screen */
  }
  if (s->have_previous) {
    int d0=(int)score[0]-(int)s->score[0], d1=(int)score[1]-(int)s->score[1];
    int orderly=(period==s->period || period==s->period+1 || (s->period==2 && period==4));
    if (!orderly || d0<0 || d1<0 || d0+d1>1) {
      s->eligible=0; s->blocked=1;
    } else {
      if (!s->goal_sent && s->period<4 && d0+d1==1 && (side==0?d0:d1)==1) {
        result|=NHL98_FIRST_GOAL; s->goal_sent=1;
      }
      if (!s->finished && s->eligible && period==4 && s->period>=2 &&
          (word(r,0x10ce)&0x40) && score[side]>score[side^1]) {
        result|=NHL98_FIRST_WIN;
        if (score[side^1]==0)result|=NHL98_SHUTOUT;
      }
    }
  }
  if (!s->have_previous && !s->blocked && period==0 && score[0]==0 && score[1]==0 &&
      time>0 && time<=duration && duration-time<=2) s->eligible=1;
  if(period==4 && (word(r,0x10ce)&0x40))s->finished=1;
  s->have_previous=1;s->side=side;s->period=period;
  memcpy(s->score,score,sizeof(score));memcpy(s->teams,teams,sizeof(teams));memcpy(s->roster,roster,sizeof(roster));
  return result;
}
