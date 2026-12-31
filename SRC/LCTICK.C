/* What happens by the clock: attacks, new monsters, hunger and healing. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Carry out the attacks the players have queued. */
void player_attacks(void)
{
     int n;
     int chan;  /* Selected BBS channel */
     int target;  /* Selected target */
     int armed;  /* Armed */
     int part;  /* Part */
     int place;  /* Place */
     int i;
     int saved;
     int killed;  /* Killed */

     killed=0;
     setmbk(gamemb);
     for (chan=0 ; nterms > chan ; chan++) {
          if (is_playing(chan) && !(VDP(chan)->rmflags&RM_PEACE)) {
               update_armor_of(chan);
               for (target=0 ; target < 6 ; target++) {
                    if (VDP(chan)->exits[target]) {
                         wander(VDP(chan)->exits[target]);
                    }
               }
               for (target=0 ; target < 4 ; target++) {
                    if (VDP(chan)->diags[target]) {
                         wander(VDP(chan)->diags[target]);
                    }
               }
          }
     }
     if (attcnt < (attrate-1)) {
          attcnt++;
     }
     else {
          attcnt=0;
          for (chan=0 ; nterms > chan ; chan++) {
               curusr(chan);
               if (is_playing(chan) && !(VDP(chan)->rmflags&RM_PEACE)) {
                    if ((target=VDP(chan)->queue[0]) > 0 && VDP(chan)->energy > 0 && random_between(1L,VDP(chan)->agi) > random_between(1L,25L)) {
                         target--;
                         if (!VDP(chan)->mon[target]) {
                              prfmsg(NOMONS);
                              output(chan);
                              rtkick(5,player_attacks);
                              movmem(&VDP(chan)->queue[1],VDP(chan)->queue,15);
                              VDP(chan)->queue[15]=0;
                              if (VDP(chan)->queue[0] != 0 || !(VDP(chan)->flags&P_AUTO)) {
                                   return;
                              }
                              VDP(chan)->flags^=P_AUTO;
                              prfmsg(AUTATT,((VDP(chan)->flags&P_AUTO) ? "On" : "Off"));
                              output(chan);
                              return;
                         }
                         armed=0;
                         for (part=0 ; part < 10 ; part++) {
                              if (VDP(chan)->off[part] > 0) {
                                   armed=1;
                                   if (VDP(chan)->energy < VDP(chan)->eng[part]) {
                                        prfmsg(ATTTIR,worn_text(worn_item(part)),wornon[part]);
                                        if (VDP(chan)->flags&P_AUTO) {
                                             /* clears all the flags */
                                             VDP(chan)->flags&=0;
                                             prfmsg(AUTATT,"Off");
                                        }
                                        output(chan);
                                   }
                                   else {
                                        provoke(chan);
                                        VDP(chan)->energy-=VDP(chan)->eng[part];
                                        if ((VDP(chan)->agi*2+VDP(chan)->off[part]*2-VDP(chan)->mondef[target]) > random_between(1L,100L)) {
                                             n=random_between(1L,(VDP(chan)->off[part]*5+VDP(chan)->str*3))-VDP(chan)->mondef[target]*3;
                                             if (n < 1) {
                                                  n=0;
                                             }
                                             if (!n) {
                                                  prfmsg(ATTFAIL,VDP(chan)->name,VDP(chan)->monnam[target],possessive(chan),worn_text(worn_item_of(part,chan)),bodypart[part]);
                                             }
                                             else {
                                                  prfmsg(ATTHIT,VDP(chan)->name,possessive(chan),worn_text(worn_item_of(part,chan)),bodypart[part],VDP(chan)->monnam[target],spr("%d",n));
                                             }
                                             tell_here();
                                             if ((VDP(chan)->monhp[target] <= n && n > 0) || VDP(chan)->monhp[target] < 0) {
                                                  killed=1;
                                                  prfmsg(KILLED,VDP(chan)->monnam[target],VDP(chan)->name);
                                                  tell_here();
                                                  setbtv(gamebb);
                                                  if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",VDP(chan)->moncls[target]),spr("%d",VDP(chan)->mon[target])),0)) {
                                                       prf("\rMonster Not Found!\r");
                                                  }
                                                  n=VDP(chan)->mongld[target];
                                                  VDP(chan)->rmgold+=n;
                                                  if (n) {
                                                       prfmsg(DRPGLD,spr("%d",n));
                                                       tell_room(VDP(chan)->room);
                                                  }
                                                  if (VDP(chan)->rmgold > MAXPILE) {
                                                       VDP(chan)->rmgold=MAXPILE;
                                                  }
                                                  setbtv(roombb);
                                                  acqbtv(&room,spr("%8s",spr("%d",VDP(chan)->room)),0);
                                                  room.gold=VDP(chan)->rmgold;
                                                  for (i=0 ; i < 10 ; i++) {
                                                       if (VDP(chan)->monitm[target][i]) {
                                                            place=0;
                                                            while (VDP(chan)->items[place] && place < 10) {
                                                                 place++;
                                                            }
                                                            if (place < 10) {
                                                                 room.items[place]=room.monitm[target][i];
                                                                 for (n=0 ; nterms > n ; n++) {
                                                                      if (in_room(n,VDP(chan)->room)) {
                                                                           VDP(n)->items[place]=room.items[place];
                                                                           VDP(n)->monitm[target][i]=0;
                                                                      }
                                                                 }
                                                            }
                                                            VDP(chan)->monitm[target][i]=room.monitm[target][i]=0;
                                                       }
                                                  }
                                                  VDP(chan)->mon[target]=0;
                                                  updbtv(&room);
                                                  prfmsg(GETEXP,spr("%ld",kill_experience()));
                                                  VDP(chan)->exp+=kill_experience();
                                                  rstbtv();
                                                  output(chan);
                                                  clrprf();
                                                  saved=usrnum;
                                                  curusr(chan);
                                                  gain_level();
                                                  anger_room(VDP(chan)->room);
                                                  save_player();
                                                  curusr(saved);
                                                  setbtv(roombb);
                                                  acqbtv(&room,spr("%8s",spr("%d",VDP(chan)->room)),0);
                                                  room.mon[target]=0;
                                                  updbtv(&room);
                                                  rstbtv();
                                                  setbtv(gamebb);
                                                  acqbtv(&monster,"MONSTERS",0);
                                                  setmem(&monster,sizeof(monster),0);
                                                  monster.number=0;
                                                  strcpy(monster.key,spr("MONSTERS"));
                                                  nummons--;
                                                  monster.maxhp=nummons;
                                                  updbtv(&monster);
                                                  rstbtv();
                                                  for (n=0 ; nterms > n ; n++) {
                                                       if (in_room(n,VDP(chan)->room)) {
                                                            VDP(n)->mon[target]=0;
                                                       }
                                                  }
                                             }
                                             else {
                                                  VDP(chan)->monhp[target]-=n;
                                                  VDP(chan)->anger[target]=more_anger(VDP(chan)->monhp[target],VDP(chan)->anger[target]);
                                                  tell_room_prompt(VDP(chan)->room);
                                                  for (n=0 ; nterms > n ; n++) {
                                                       if (in_room(n,VDP(chan)->room)) {
                                                            VDP(n)->monhp[target]=VDP(chan)->monhp[target];
                                                       }
                                                  }
                                                  setbtv(roombb);
                                                  acqbtv(&room,spr("%8s",spr("%d",VDP(chan)->room)),0);
                                                  room.monhp[target]=VDP(chan)->monhp[target];
                                                  room.anger[target]=VDP(chan)->anger[target];
                                                  updbtv(&room);
                                                  rstbtv();
                                             }
                                        }
                                        else {
                                             prfmsg(ATTMIS,VDP(chan)->name,possessive(chan),worn_text(worn_item_of(part,chan)),bodypart[part],VDP(chan)->monnam[target]);
                                             VDP(chan)->anger[target]=more_anger(VDP(chan)->monhp[target],VDP(chan)->anger[target]);
                                             tell_here();
                                        }
                                        if (VDP(chan)->breaks[part] >= random_between(1L,1001L)) {
                                             prfmsg(BRKNIT,wornon[part]);
                                             VDP(chan)->off[part]=0;
                                             VDP(chan)->def[part]=0;
                                             VDP(chan)->body[part]=0;
                                             update_armor_of(chan);
                                             output(chan);
                                        }
                                   }
                              }
                              if (killed) {
                                   part=10;
                              }
                         }
                         if (!armed) {
                              prfmsg(NOWEAP);
                              if (VDP(chan)->flags&P_AUTO) {
                                   VDP(chan)->flags&=0;
                                   prfmsg(AUTATT,"Off");
                              }
                              output(chan);
                         }
                         movmem(&VDP(chan)->queue[1],VDP(chan)->queue,15);
                         VDP(chan)->queue[15]=0;
                         if (!VDP(chan)->queue[0] && (VDP(chan)->flags&P_AUTO)) {
                              VDP(chan)->queue[0]=VDP(chan)->target+1;
                         }
                    }
               }
          }
     }
     rstmbk();
}

/* Now and then a monster appears in some room. */
void new_monsters(void)
{
     int n;
     int place;  /* Place */
     int count;  /* Number of entries */
     long number;  /* Record identifier */
     int i;
     int j;

     setmbk(gamemb);
     if (nummons < (highroom*monrat) && nummons < maxmons) {
          number=random_between(1L,(highroom+1));
          setbtv(roombb);
          if (acqbtv(&room,spr("%8s",spr("%ld",number)),0)) {
               place=0;
               while (room.mon[place] && place < 5) {
                    place++;
               }
               rstbtv();
               if (place < 5) {
                    setbtv(gamebb);
                    monster.maxhp=0;
                    acqbtv(&monster,spr("M%3sCLASS",spr("%d",room.class)),0);
                    n=random_between(0L,(monster.maxhp+1));
                    if (acqbtv(&monster,spr("M%3s%5s",spr("%d",room.class),spr("%d",n)),0)) {
                         i=0;
                         count=0;
                         while (i < 5) {
                              if (room.mon[i]) {
                                   count++;
                              }
                              i++;
                         }
                         if (monster.most > count) {
                              strcpy(room.monnam[place],monster.name);
                              room.monhp[place]=random_between(monster.minhp,(monster.maxhp+1));
                              room.monoff[place]=monster.offense;
                              room.mondef[place]=monster.defense;
                              room.mon[place]=n;
                              strcpy(room.monspl[place],monster.spell);
                              room.moncls[place]=monster.class;
                              room.anger[place]=monster.anger;
                              room.mongld[place+1]=random_between((monster.gold/2),(monster.gold*2));
                              if (room.mongld[place+1] > MAXPILE) {
                                   room.mongld[place+1]=MAXPILE;
                              }
                              for (j=0 ; j < 10 ; j++) {
                                   if (random_between(1L,100L) <= (long)monster.chance[j] && monster.items[j]) {
                                        i=0;
                                        while (room.monitm[place][i] && i < 10) {
                                             i++;
                                        }
                                        if (i < 10) {
                                             room.monitm[place][i]=monster.items[j];
                                             for (n=0 ; nterms > n ; n++) {
                                                  if (in_room(n,room.number)) {
                                                       VDP(n)->monitm[place][i]=monster.items[j];
                                                  }
                                             }
                                        }
                                   }
                              }
                              acqbtv(&monster,"MONSTERS",0);
                              setmem(&monster,sizeof(monster),0);
                              monster.number=0;
                              strcpy(monster.key,"MONSTERS");
                              nummons++;
                              monster.maxhp=nummons;
                              updbtv(&monster);
                              rstbtv();
                              setbtv(roombb);
                              strcpy(room.key,spr("%8s",spr("%ld",number)));
                              acqbtv(NULL,spr("%8s",spr("%ld",number)),0);
                              updbtv(&room);
                              prfmsg(NEWMON,room.monnam[place]);
                              tell_room(number);
                              for (i=0 ; nterms > i ; i++) {
                                   if (in_room(i,number)) {
                                        VDP(i)->mon[place]=room.mon[place];
                                        strcpy(VDP(i)->monnam[place],room.monnam[place]);
                                        strcpy(VDP(i)->monspl[place],room.monspl[place]);
                                        VDP(i)->monhp[place]=room.monhp[place];
                                        VDP(i)->monoff[place]=room.monoff[place];
                                        VDP(i)->mondef[place]=room.mondef[place];
                                        VDP(i)->moncls[place]=room.moncls[place];
                                        VDP(i)->anger[place]=room.anger[place];
                                        VDP(i)->mongld[place]=room.mongld[place+1];
                                   }
                              }
                         }
                    }
               }
          }
     }
     rtkick(monbir,new_monsters);
}

/* The monsters attack the players. */
void monster_attacks(void)
{
     int victim;  /* Victim */
     int chan;  /* Selected BBS channel */
     int place;  /* Place */
     int damage;  /* Encoded damage roll */
     int saved;

     setmbk(gamemb);
     saved=usrnum;
     for (chan=0 ; nterms > chan ; chan++) {
          if (is_playing(chan)) {
               if (!is_stunned(chan)) {
                    if (VDP(chan)->rmflags&RM_HEALING) {
                         recover_health(chan);
                    }
                    if (VDP(chan)->food) {
                         recover_slowly(chan);
                    }
                    if (VDP(chan)->rmflags&RM_TIRING) {
                         prfmsg(YOUSLERM);
                         VDP(chan)->energy-=15;
                         if (VDP(chan)->energy < 0) {
                              VDP(chan)->energy=0;
                         }
                         output(chan);
                    }
                    for (place=0 ; place < 3 ; place++) {
                         if (VDP(chan)->speed > 1) {
                              VDP(chan)->speed-=1;
                         }
                    }
                    refresh_prompt(chan);
                    curusr(chan);
               }
               for (victim=chan+1 ; nterms > victim ; victim++) {
                    if (in_room(victim,VDP(chan)->room)) {
                         break;
                    }
               }
               if (nterms == victim && !(VDP(chan)->rmflags&RM_PEACE)) {
                    for (place=0 ; place < 5 ; place++) {
                         if (VDP(chan)->mon[place]) {
                              victim=pick_victim(VDP(chan)->room);
                              if (victim >= 0 && random_between(1L,15L) < (long)VDP(victim)->anger[place] && is_visible(victim)) {
                                   calm_down(victim);
                                   if (is_stunned(victim)) {
                                        prfmsg(ATTWHUNC);
                                        wake_up(victim);
                                   }
                                   if (random_between(1L,VDP(victim)->monoff[place]) > random_between(0L,(VDP(victim)->armor+1))) {
                                        damage=roll_dice(VDP(victim)->monoff[place]);
                                        if (VDP(victim)->armor < damage/3) {
                                             damage-=VDP(victim)->armor;
                                        }
                                        else {
                                             damage/=3;
                                        }
                                        if (damage < 1) {
                                             prfmsg(MONFAIL,VDP(victim)->monnam[place],place+1,VDP(victim)->name);
                                             damage=0;
                                        }
                                        else {
                                             prfmsg(MONHIT,VDP(victim)->monnam[place],place+1,VDP(victim)->name,spr("%d",damage));
                                        }
                                        tell_room_prompt(VDP(victim)->room);
                                        if (VDP(victim)->hp < damage) {
                                             prfmsg(KILLED,VDP(victim)->name,VDP(victim)->monnam[place]);
                                             kill_player(victim);
                                             place=5;
                                        }
                                        else if (damage > 0) {
                                             monster_spell(victim,place);
                                             if (((VDP(victim)->maxhp*2)/3) < damage) {
                                                  stun_player(victim);
                                             }
                                             VDP(victim)->hp-=damage;
                                        }
                                   }
                                   else {
                                        prfmsg(MONMIS,VDP(victim)->monnam[place],place+1,VDP(victim)->name);
                                        tell_room_prompt(VDP(victim)->room);
                                   }
                              }
                         }
                    }
               }
          }
     }
     curusr(saved);
     rtkick(monanger,monster_attacks);
}

/* Every 15 seconds: hunger, healing, poison, and what the monsters do meanwhile. */
void pass_time(void)
{
     int chan;  /* Selected BBS channel */
     int i;
     int saved;

     setmbk(gamemb);
     for (chan=0 ; nterms > chan ; chan++) {
          if (is_playing(chan)) {
               saved=usrnum;
               curusr(chan);
               dizziness_fades(chan);
               calm_down(chan);
               blindness_fades(chan);
               deafness_fades(chan);
               invisibility_fades(chan);
               update_armor_of(chan);
               save_player();
               if (is_stunned(chan)) {
                    for (i=0 ; i < 2 ; i++) {
                         if (is_dying(chan)) {
                              recover_health(chan);
                         }
                    }
                    for (i=0 ; i < 2 ; i++) {
                         if (eat(chan)) {
                              recover_health(chan);
                         }
                    }
                    wake_up(chan);
               }
               if (eat(chan) && !poison_hurts(chan) && !(VDP(chan)->rmflags&RM_POISON)) {
                    recover_health(chan);
               }
               if (VDP(chan)->rmflags&RM_POISON) {
                    prf("This room is hurting you!\r");
                    output(chan);
                    poisoned_room(chan);
               }
               feed_monster(VDP(chan)->room);
               curusr(saved);
          }
     }
     feed_monster(random_between(1L,(highroom+1)));
     rtkick(15,pass_time);
     rstmbk();
}

/* One monster of the room eats what lies there and may pick up gold or an item. */
void feed_monster(long number)
{
     int place;  /* Place */
     int slot;  /* Selected table position */
     int i;
     int chan;  /* Selected BBS channel */

     setbtv(roombb);
     if (acqbtv(&room,spr("%8s",spr("%ld",number)),0)) {
          place=random_between(0L,5L);
          while (!room.mon[place] && place < 5) {
               place++;
          }
          if (place < 5) {
               setbtv(gamebb);
               if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",room.moncls[place]),spr("%d",room.mon[place])),0)) {
                    prf("\rMonster Not Found!\r");
               }
               else {
                    room.monhp[place]+=room.food;
                    if (room.monhp[place] > monster.maxhp) {
                         room.monhp[place]=monster.maxhp;
                    }
                    else if (room.monhp[place] < monster.minhp) {
                         room.monhp[place]=monster.minhp;
                    }
                    room.food-=monster.maxhp-room.monhp[place]+10;
                    if (room.food < 0) {
                         room.food=0;
                    }
                    if (room.monhp[place] > monster.maxhp) {
                         room.monhp[place]=monster.maxhp;
                    }
                    else if (room.monhp[place] < monster.minhp) {
                         room.monhp[place]=monster.minhp;
                    }
                    for (chan=0 ; nterms > chan ; chan++) {
                         if (in_room(chan,room.number)) {
                              VDP(chan)->rmfood=room.food;
                              VDP(chan)->monhp[place]=room.monhp[place];
                         }
                    }
                    if ((long)monster.greed > random_between(1L,101L)) {
                         if (room.gold) {
                              room.mongld[place+1]+=room.gold;
                              if (room.mongld[place+1] > MAXPILE) {
                                   room.mongld[place+1]=MAXPILE;
                              }
                              room.gold=0;
                              less_anger(room.monhp[place],room.anger[place]);
                              for (chan=0 ; nterms > chan ; chan++) {
                                   if (in_room(chan,room.number)) {
                                        VDP(chan)->rmgold=room.gold;
                                        prfmsg(GLDTOOK,room.monnam[place]);
                                        VDP(chan)->mongld[place]=room.mongld[place+1];
                                        output(chan);
                                        clrprf();
                                   }
                              }
                         }
                         slot=0;
                         while (room.monitm[place][slot] && slot < 10) {
                              slot++;
                         }
                         if (slot < 10) {
                              i=0;
                              while (!room.items[i] && i < 10) {
                                   i++;
                              }
                              if (i < 10 && acqbtv(&item,spr("I%5s",spr("%d",room.items[i])),0)) {
                                   room.monitm[place][slot]=room.items[i];
                                   room.items[i]=0;
                                   less_anger(room.monhp[slot],room.anger[slot]);
                                   for (chan=0 ; nterms > chan ; chan++) {
                                        if (in_room(chan,room.number)) {
                                             VDP(chan)->items[i]=0;
                                             VDP(chan)->monitm[place][slot]=room.monitm[place][slot];
                                             prfmsg(ITTOOK,room.monnam[place],item.name);
                                             output(chan);
                                             clrprf();
                                        }
                                   }
                              }
                         }
                    }
               }
               rstbtv();
          }
          updbtv(&room);
     }
     rstbtv();
}

/* Choose the possessive pronoun for a player. */
char *possessive(int chan)
{
     if (VDP(chan)->sex == 'M') {
          return("his");
     }
     else if (VDP(chan)->sex == 'F') {
          return("her");
     }
     else {
          return("its");
     }
}
