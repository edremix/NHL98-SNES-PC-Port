#include "nhl98_achievement_state.h"
#include <string.h>
static unsigned word(const uint8_t *r,unsigned a){return r[a]|((unsigned)r[a+1]<<8);}
void nhl98_achievement_reset(Nhl98AchievementState *s,int loaded){memset(s,0,sizeof(*s));s->blocked=loaded!=0;}
static void reset_match(Nhl98AchievementState *s,int blocked){Nhl98PlayoffPending pending=s->playoff;nhl98_achievement_reset(s,blocked);s->playoff=pending;}
/* Guest playoff completion routine finds the winning team in this 16-team
   list and increments its series-won byte. Slot bank 30/31 maps to 0/0x2000. */
static int rounds(const uint8_t *r,const uint8_t *sr,size_t n,unsigned team,unsigned *value,unsigned *slot,unsigned *fingerprint){
 unsigned ids=0,hash=2166136261u,index=99,i,off;
 *slot=word(r,0x2024);if(!sr||n<0x4000||*slot>1)return 0;off=*slot*0x2000;
 for(i=0;i<16;i++){
  unsigned id=sr[off+0x1bbd + i];if(id>=26||(ids&(1u<<id)))return 0;
  ids|=1u<<id;hash=(hash^id)*16777619u;if(id==team)index=i;
 }
 if(index==99)return 0;*value=sr[off+0x1e8d + index];*fingerprint=hash;
 return *value<=4;
}
static int clinch_game(const uint8_t *r,const uint8_t *sr,size_t n,unsigned side){
 unsigned slot=word(r,0x2024),record=0x10000 + word(r,0x2bf0),index,wins;
 if(!sr||n<0x4000||slot>1)return 0;
 if(!sr[0x3ec7])return 1; /* single-game playoff series */
 if(record+0x3a>0x20000)return 0;
 if(word(r,record+2)!=word(r,0x17f2)||word(r,record+4)!=word(r,0x17f0))return 0;
 index=word(r,record+0x38);if(index>=15)return 0;
 wins=sr[slot*0x2000 + 0x1e7e + index];
 return ((wins>>(side?4:0))&15)==3&&((wins>>(side?0:4))&15)<4;
}
static unsigned playoff_poll(Nhl98AchievementState *s,const uint8_t *r,const uint8_t *sr,size_t n){
 unsigned value,slot,hash,result=0;Nhl98PlayoffPending *q=&s->playoff;
 if(!q->active)return 0;
 if(word(r,0x187f)!=3||!rounds(r,sr,n,q->team,&value,&slot,&hash)||slot!=q->slot||hash!=q->fingerprint){return 0;}
 if(value==q->before+1){result=NHL98_ROUND_1<<q->before;q->active=0;}
 else if(value!=q->before)q->active=0;
 return result;
}
unsigned nhl98_achievement_step_full(Nhl98AchievementState *s,const uint8_t *r,size_t n,const uint8_t *sr,size_t sn){
 unsigned score[2],teams[2],roster[5],human[2]={0,0},period,time,duration,side,i,result,mode,records;
 if(!r||n!=0x20000){nhl98_achievement_reset(s,1);return 0;}
 result=playoff_poll(s,r,sr,sn);mode=word(r,0x187f);
 /* USA 03cad2d2: normal exhibition and actual playoff games, never season
    simulations, demos, shootouts or skills modes. Keep pending clinches while
    the guest moves from a finished game into the playoff results UI. */
 if(!((mode==0&&word(r,0x1870)==11)||(mode==3&&word(r,0x1870)==3))){reset_match(s,0);return result;}
 score[0]=word(r,0x12ce);score[1]=word(r,0x12d0);teams[0]=word(r,0x17f0);teams[1]=word(r,0x17f2);
 period=word(r,0x1128);time=word(r,0x112a);duration=word(r,0x17da);records=word(r,0x20e8);
 for(i=0;i<5;i++){
  roster[i]=word(r,0x17dc + i*2);
  if(roster[i]==1)human[0]++;else if(roster[i]==2)human[1]++;
  else if(roster[i]>3){reset_match(s,s->blocked||s->have_previous);return result;}
 }
 if((human[0]!=0)==(human[1]!=0)||teams[0]>=26||teams[1]>=26||teams[0]==teams[1]||period>4||
    score[0]>99||score[1]>99||!duration||duration>1200||time>1200){reset_match(s,s->blocked||s->have_previous);return result;}
 side=human[0]?0:1;
 if(s->have_previous&&(s->side!=side||s->mode!=mode||memcmp(s->teams,teams,sizeof(teams))||memcmp(s->roster,roster,sizeof(roster))))reset_match(s,1);
 if(s->have_previous&&s->finished&&period==0&&!score[0]&&!score[1])reset_match(s,0);
 if(s->have_previous){
  int d0=(int)score[0]-(int)s->score[0],d1=(int)score[1]-(int)s->score[1];
  int orderly=period==s->period||period==s->period+1||(s->period==2&&period==4);
  if(!orderly||d0<0||d1<0||d0+d1>1){s->eligible=0;s->blocked=1;s->goal_pending=0;}
  else{
   if(s->period<4&&d0+d1==1){
    s->goal_pending=0;
    if((side==0?d0:d1)==1){
     if(!s->goal_sent){result|=NHL98_FIRST_GOAL;s->goal_sent=1;}
     s->goal_pending=1;s->goal_age=0;s->record_stable=0;s->record_before=s->record_count;
     memcpy(s->goal_record_before,s->last_record,6);memcpy(s->goal_players,s->player_goals,sizeof(s->goal_players));
    }
   }
   /* The authoritative six-byte goal record is written AFTER the scoreboard.
      Wait at least two frame boundaries, so a partially written guest record
      cannot look like an under-strength goal. Its strength byte is 2 + the
      scoring side's player-count advantage; bit 7 identifies the away side. */
   if(s->goal_pending&&++s->goal_age>=2&&records>=6&&records<=600&&records%6==0&&
      (records==s->record_before+6||(records==600&&s->record_before==600&&memcmp(r+0x20ea + 594,s->goal_record_before,6)))){
    const uint8_t *rec=r+0x20ea + records-6;unsigned strength=rec[2]&0x7f,scorer=rec[3];
    if(!s->record_stable||memcmp(rec,s->candidate_record,6)){memcpy(s->candidate_record,rec,6);s->record_stable=1;}
    else s->record_stable++;
    int players_ok=(scorer<26||scorer==255)&&(rec[4]<26||rec[4]==255)&&(rec[5]<26||rec[5]==255)&&
      (scorer==255||rec[4]!=scorer)&&(scorer==255||rec[5]!=scorer)&&(rec[4]==255||rec[4]!=rec[5]);
    if(s->record_stable>=2&&players_ok&&(unsigned)(rec[2]>>7)==side&&strength<=4){
     if(word(r,0x1887)==1){if(strength>2)result|=NHL98_POWER_PLAY;else if(strength<2)result|=NHL98_SHORT_HANDED;}
     if(scorer<26&&s->goal_players[scorer]==2&&r[0x1436 + side*26+scorer]==3)result|=NHL98_HAT_TRICK;
     s->goal_pending=0;
    }
   }
   if(!s->finished&&s->eligible&&period==4&&s->period>=2&&(word(r,0x10ce)&0x40)&&score[side]>score[side^1]){
    result|=NHL98_FIRST_WIN;if(!score[side^1])result|=NHL98_SHUTOUT;
    if(s->fair_clean&&word(r,0x1887)==1&&!word(r,0x128a + side*2)&&!word(r,0x128e + side*2))result|=NHL98_FAIR_PLAY;
    if(mode==3&&s->round_valid&&s->clinch_possible){s->playoff=(Nhl98PlayoffPending){1,teams[side],s->round_start,s->round_slot,s->round_fingerprint};result|=playoff_poll(s,r,sr,sn);}
   }
  }
 }
 if(!s->have_previous&&!s->blocked&&period==0&&!score[0]&&!score[1]&&time&&time<=duration&&duration-time<=2){
  s->eligible=1;s->fair_clean=word(r,0x1887)==1&&!word(r,0x128a + side*2)&&!word(r,0x128e + side*2);
  s->playoff.active=0;
  if(mode==3)s->clinch_possible=clinch_game(r,sr,sn,side);
  if(mode==3)s->round_valid=rounds(r,sr,sn,teams[side],&s->round_start,&s->round_slot,&s->round_fingerprint)&&s->round_start<4;
 }
 if(word(r,0x1887)!=1||word(r,0x128a + side*2)||word(r,0x128e + side*2))s->fair_clean=0;
 if(period==4&&(word(r,0x10ce)&0x40))s->finished=1;
 s->have_previous=1;s->side=side;s->period=period;s->mode=mode;s->record_count=records;
 for(i=0;i<26;i++)s->player_goals[i]=r[0x1436 + side*26+i];
 if(records>=6&&records<=600&&records%6==0)memcpy(s->last_record,r+0x20ea + records-6,6);
 memcpy(s->score,score,sizeof(score));memcpy(s->teams,teams,sizeof(teams));memcpy(s->roster,roster,sizeof(roster));return result;
}
unsigned nhl98_achievement_step(Nhl98AchievementState *s,const uint8_t *ram,size_t size){return nhl98_achievement_step_full(s,ram,size,NULL,0);}
