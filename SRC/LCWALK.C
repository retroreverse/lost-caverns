/* Walking, entering and fleeing; monsters that wander. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Resolve a movement command. */
int walk_command(void)
{
     int dir;  /* Direction of travel */
     long next;  /* Continue to the next line */
     char i;
     char pick;  /* Pick */
     char ways;  /* Ways */

     if (margc == 1 && sameas(margv[0],entcmd)) {
          VDA->energy-=2;
          if ((VDA->flags&P_DIZZY) && random_between(1L,3L) != 1) {
               if (VDA->shop == 1) {
                    prfmsg(YOU2DIZZ,spr("bank"));
               }
               else if (VDA->shop >= 10) {
                    prfmsg(YOU2DIZZ,spr("shop"));
               }
               else if (VDA->shop == 0) {
                    prfmsg(NOSHOP);
               }
          }
          else if (VDA->energy > 0) {
               if (VDA->flags&P_AUTO) {
                    /* the original has ! where ~ is meant: this clears all the flags */
                    VDA->flags&=!P_AUTO;
                    prfmsg(AUTATT,"Off");
               }
               output(usrnum);
               if (VDA->shop == 1) {
                    prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
                    output(usrnum);
                    prfmsg(ENTBNK,VDA->name);
                    VDA->lastroom=VDA->room;
                    tell_others(VDA->room);
               }
               else if (VDA->shop >= 10) {
                    if (load_shop()) {
                         show_shop();
                         output(usrnum);
                         prfmsg(usrptr->substt=ENTSHP,VDA->name);
                         VDA->lastroom=VDA->room;
                         tell_others(VDA->room);
                    }
               }
               else if (VDA->shop == 0) {
                    prfmsg(NOSHOP);
               }
               else {
                    prfmsg(SHOPNA);
               }
          }
          else {
               prfmsg(YOUGONEC);
               VDA->energy=0;
          }
     }
     else if (margc == 1 && (dir=direction(margv[0]))) {
          if (VDA->speed >= 3 && random_between(1L,VDA->agi*VDA->agi) < VDA->agi*(VDA->speed-1)) {
               prfmsg(STUMBLEA);
               VDA->hp-=5;
               VDA->energy-=5;
               VDA->speed-=2;
          }
          if (VDA->hp < 0) {
               kill_player(usrnum);
          }
          if (dir == 5) {
               VDA->energy-=4;
          }
          else if (dir == 6) {
               VDA->energy--;
          }
          else {
               VDA->energy-=2;
          }
          if (weight_limit() < weight_carried()) {
               VDA->energy-=weight_carried()-weight_limit()/10+1;
               if (random_between(1L,VDA->agi*VDA->agi/weight_carried()) < (long)VDA->agi && VDA->str <= weight_carried()) {
                    prfmsg(STUMBLES);
                    VDA->hp-=5;
                    VDA->energy-=5;
               }
          }
          if ((VDA->flags&P_DIZZY) && random_between(1L,3L) != 1) {
               prfmsg(YOU2DIZY);
          }
          else if (VDA->energy >= 0) {
               if (VDA->flags&P_AUTO) {
                    VDA->flags&=!P_AUTO;
                    prfmsg(AUTATT,"Off");
               }
               output(usrnum);
               VDA->dir=dir;
               if ((next=next_room()) == 0) {
                    if (hasmkey(GAMEOP) && (regist != 0 || highroom < 15)) {
                         prfmsg(usrptr->substt=MAKERM);
                    }
                    else {
                         prfmsg(WLBUMP);
                    }
               }
               else {
                    VDA->lastroom=VDA->room;
                    VDA->room=next;
                    VDA->speed++;
                    enter_room();
               }
          }
          else {
               prfmsg(YOUGONEC);
               VDA->energy=0;
          }
     }
     else if (margc == 1 && sameas(margv[0],fleecmd)) {
          for (ways=0,i=0 ; i < 10 ; i++) {
               if (exit_to(i) && !(room.exitflg&HIDDEN(i)) && exit_to(i) != VDA->room) {
                    ways++;
               }
          }
          if (ways == 0) {
               prfmsg(NOWAYFLE);
          }
          else {
               pick=random_between(1L,ways+1);
               i=0;
               ways=0;
               while (ways != pick) {
                    i++;
                    if (exit_to(i) && !(room.exitflg&HIDDEN(i)) && exit_to(i) != VDA->room) {
                         ways++;
                    }
               }
               VDA->energy-=2;
               if ((VDA->flags&P_DIZZY) && random_between(1L,3L) != 1) {
                    prfmsg(YOU2DIZY);
               }
               else {
                    VDA->lastroom=VDA->room;
                    VDA->room=exit_to(i);
                    prfmsg(YOUUFLEE,dirstg[i+1]);
                    enter_room();
               }
          }
     }
     else {
          return(0);
     }
     return(1);
}

/* Perhaps a monster of this room walks to a neighbor room where players are. */
void wander(long number)
{
     int i;
     int place;  /* Place */
     int chan;  /* Selected BBS channel */
     int dir;  /* Direction of travel */
     long next;  /* Continue to the next line */

     if (random_between(1L,movefreq) == 1) {
          for (chan=0 ; nterms > chan ; chan++) {
               if (in_room(chan,number) && is_visible(chan)) {
                    return;
               }
          }
          setbtv(roombb);
          if (!acqbtv(&room,spr("%8s",spr("%d",number)),0)) {
               rstbtv();
          }
          else {
               rstbtv();
               dir=random_between(0L,10L);
               next=dir < 6 ? room.exits[dir] : room.diags[dir-6];
               if (next) {
                    setbtv(roombb);
                    if (!acqbtv(vdatmp,spr("%8s",spr("%d",next)),0)) {
                         rstbtv();
                         return;
                    }
                    rstbtv();
                    chan=0;
                    i=0;
                    while (nterms > chan) {
                         if (in_room(chan,next)) {
                              i=1;
                         }
                         chan++;
                    }
                    if (i) {
                         place=0;
                         while (TMPR->mon[place] && place < 5) {
                              place++;
                         }
                         if (place != 5 && TMPR->class == room.class) {
                              i=random_between(0L,5L);
                              if (room.mon[i] && (room.moncls[i] == TMPR->class || room.moncls[i] == UNIQUES || TMPR->class == room.class)) {
                                   room.monhp[i]+=room.food;
                                   setbtv(gamebb);
                                   if (acqbtv(&monster,spr("M%3s%5s",spr("%d",room.moncls[i]),spr("%d",room.mon[i])),0)) {
                                        room.food-=monster.maxhp-room.monhp[i]+10;
                                        if (room.food < 0) {
                                             room.food=0;
                                        }
                                        if (room.monhp[i] > monster.maxhp) {
                                             room.monhp[i]=monster.maxhp;
                                        }
                                        else if (room.monhp[i] < monster.minhp) {
                                             room.monhp[i]=monster.minhp;
                                        }
                                        rstbtv();
                                        TMPR->mon[place]=room.mon[i];
                                        strcpy(TMPR->monnam[place],room.monnam[i]);
                                        strcpy(TMPR->monspl[place],room.monspl[i]);
                                        TMPR->monhp[place]=room.monhp[i];
                                        TMPR->monoff[place]=room.monoff[i];
                                        TMPR->mondef[place]=room.mondef[i];
                                        TMPR->moncls[place]=room.moncls[i];
                                        TMPR->anger[place]=room.anger[i];
                                        setbtv(roombb);
                                        updbtv(vdatmp);
                                        acqbtv(&room,spr("%8s",spr("%d",number)),0);
                                        room.mon[i]=0;
                                        room.monnam[i][0]=0;
                                        room.monhp[i]=0;
                                        room.monoff[i]=0;
                                        room.mondef[i]=0;
                                        room.moncls[i]=0;
                                        room.anger[i]=0;
                                        room.monspl[i][0]=0;
                                        updbtv(&room);
                                        rstbtv();
                                        for (chan=0 ; nterms > chan ; chan++) {
                                             if (in_room(chan,next)) {
                                                  VDP(chan)->mon[place]=TMPR->mon[place];
                                                  strcpy(VDP(chan)->monnam[place],TMPR->monnam[place]);
                                                  VDP(chan)->monhp[place]=TMPR->monhp[place];
                                                  VDP(chan)->off[place]=TMPR->monoff[place];
                                                  VDP(chan)->def[place]=TMPR->mondef[place];
                                                  VDP(chan)->moncls[place]=TMPR->moncls[place];
                                                  VDP(chan)->anger[place]=TMPR->anger[place];
                                             }
                                        }
                                        prfmsg(MONENT,TMPR->monnam[place]);
                                        tell_room(next);
                                   }
                              }
                         }
                    }
               }
          }
     }
}
