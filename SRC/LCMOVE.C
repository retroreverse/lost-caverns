/* Special moves: using them and the move editor. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Is the first word the start of a move this player may use? */
int try_move(void)
{
     char word[120];  /* Word */

     setbtv(gamebb);
     stzcpy(word,margv[0],110);
     if (agebtv(&move,spr("1%s",strupr(word)),0) && sameto(spr("1%3s",strupr(word)),move.key) && (move.races&(long)(1<<VDA->race)) && (move.classes&(long)(1<<VDA->class))) {
          use_move();
     }
     else {
          rstbtv();
          return(0);
     }
     rstbtv();
     return(1);
}

/* Display the move editor choices. */
void show_move_menu(void)
{
     prfmsg(MOVSH1A,&MOVV->key[1],MOVV->level,MOVV->creator);
     prfmsg(MOVSH2A,MOVV->success,MOVV->damage,MOVV->energy);
     prfmsg(MOVSH3A,MOVV->hit,MOVV->miss);
     prfmsg(usrptr->substt=MOVEDT);
}

/* Tell both rooms that the player walked from one to the other. */
void announce_walk(void)
{
     int dir;  /* Direction of travel */

     if (!VDA->invis) {
          dir=direction(margv[0]);
          prfmsg(ENTRMS,VDA->name,dirstg[direction_to(dir ? VDA->lastroom : 0L)]);
          tell_others(VDA->room);
          prfmsg(EXITMS,VDA->name,dirstg[dir]);
          tell_others(VDA->lastroom);
     }
}

/* Insert a new move definition. */
void save_new_move(void)
{
     setbtv(gamebb);
     if (!acqbtv(NULL,vdaptr,0)) {
          strcpy(MOVV->creator,usaptr->userid);
          if (dinsbtv(&vdaptr)) {
               prf("\33[0;36mMove saved!");
          }
          else {
               prf("\33[1;31mMove is already in file, cannot be saved!");
               shocst("LC: Attempt to create dupe name","");
          }
     }
}

/* Replace a stored move definition. */
void update_move(void)
{
     setbtv(gamebb);
     if (acqbtv(&move,vdaptr,0)) {
          setmem(&move,sizeof(move),0);
          strcpy(move.key,vdaptr);
          strcpy(move.miss,MOVV->miss);
          move.races=MOVV->races;
          move.classes=MOVV->classes;
          move.level=MOVV->level;
          move.success=MOVV->success;
          move.damage=MOVV->damage;
          move.energy=MOVV->energy;
          strcpy(move.hit,MOVV->hit);
          strcpy(move.creator,usaptr->userid);
          updbtv(&move);
     }
}

/* Fetch a special move by key. */
int load_move(void)
{
     setbtv(gamebb);
     if (acqbtv(&move,vdaptr,0)) {
          strcpy(MOVV->miss,move.miss);
          MOVV->races=move.races;
          MOVV->classes=move.classes;
          MOVV->level=move.level;
          MOVV->success=move.success;
          MOVV->damage=move.damage;
          MOVV->energy=move.energy;
          strcpy(MOVV->hit,move.hit);
          strcpy(VDA->creator,move.creator);
          return(1);
     }
     else {
          return(0);
     }
}

/* Enumerate the available moves. */
void list_moves(void)
{
     int count;  /* Number of entries */

     count=0;
     setbtv(gamebb);
     prfmsg(MOVLST);
     strcpy(move.key,spr("1"));
     while (agtbtv(&move,move.key,0) && move.key[0] == '1') {
          prf("%s, ",&move.key[1]);
          count++;
     }
     if (!count) {
          prf("There are no moves yet");
     }
     prf("\r\r");
}

/* Return the editor to its move menu. */
void back_to_move_menu(void)
{
     if (session->flags&S_EDITING) {
          prfmsg(usrptr->substt=MOVEDT);
     }
     else {
          show_move_menu();
     }
}

/* Use the move in `move` on a monster (its number, 1-5) or on a player (a name). */
void use_move(void)
{
     int target;  /* Selected target */
     int damage;  /* Encoded damage roll */
     int chan;  /* Selected BBS channel */
     int i;
     int n;
     int place;  /* Place */
     int resist;  /* Resist */
     int power;  /* Effect strength */
     long amount;  /* Quantity being transferred */

     if (VDA->level >= move.level) {
          if (margc == 2 && strlen(margv[1]) == 1 && margv[1][0] > '0' && margv[1][0] < '6') {
               target=margv[1][0]-'1';
               if (VDA->mon[target]) {
                    if (VDA->energy >= move.energy) {
                         VDA->energy-=move.energy;
                         if ((move.success+VDA->agi-VDA->mondef[target]*2) > random_between(1L,105L)) {
                              if (move.damage) {
                                   damage=(int)random_between(1L,(move.damage+VDA->str*2))-VDA->mondef[target]*2-VDA->monoff[target];
                              }
                              else {
                                   damage=0;
                              }
                              if (damage < 1 && move.damage) {
                                   damage=0;
                                   prfmsg(MOVEFAIL,VDA->name,VDA->monnam[target]);
                              }
                              else {
                                   prf(move.hit,VDA->name,VDA->monnam[target],spr("%d",damage));
                                   prf("\r");
                              }
                              tell_here();
                              VDA->monhp[target]-=damage;
                              if (VDA->monhp[target] <= 0) {
                                   prfmsg(KILLED,VDA->monnam[target],VDA->name);
                                   tell_here();
                                   setbtv(gamebb);
                                   acqbtv(&monster,spr("M%3s%5s",spr("%d",VDA->moncls[target]),spr("%d",VDA->mon[target])),0);
                                   amount=VDA->mongld[target];
                                   if (amount > MAXPILE) {
                                        amount=MAXPILE;
                                   }
                                   VDA->rmgold+=(int)amount;
                                   if (amount) {
                                        prfmsg(DRPGLD,spr("%d",amount));
                                        tell_here();
                                   }
                                   if (VDA->gold > MAXPILE) {
                                        VDA->gold=MAXPILE;
                                   }
                                   VDA->mon[target]=0;
                                   setbtv(roombb);
                                   acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                                   room.gold=VDA->rmgold;
                                   for (i=0 ; i < 10 ; i++) {
                                        if (VDA->monitm[target][i]) {
                                             place=0;
                                             while (VDA->items[place] && place < 10) {
                                                  place++;
                                             }
                                             if (place < 11) {
                                                  VDA->items[place]=VDA->monitm[target][i];
                                                  room.items[place]=room.monitm[target][i];
                                                  for (damage=0 ; nterms > damage ; damage++) {
                                                       if (in_room(damage,VDP(damage)->room) && usrnum != damage) {
                                                            VDP(damage)->items[place]=room.monitm[target][i];
                                                       }
                                                  }
                                             }
                                        }
                                   }
                                   updbtv(&room);
                                   prfmsg(GETEXP,spr("%ld",kill_experience()));
                                   VDA->exp+=kill_experience();
                                   rstbtv();
                                   output(usrnum);
                                   clrprf();
                                   gain_level();
                                   anger_room(VDA->room);
                                   tell_room_prompt(VDA->room);
                                   save_player();
                                   setbtv(roombb);
                                   acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                                   strcpy(room.key,spr("%8s",spr("%d",VDA->room)));
                                   room.mon[target]=0;
                                   updbtv(&room);
                                   rstbtv();
                                   setbtv(gamebb);
                                   acqbtv(&monster,"MONSTERS",0);
                                   setmem(&monster,sizeof(monster),0);
                                   monster.number=0;
                                   strcpy(monster.key,"MONSTERS");
                                   nummons--;
                                   monster.maxhp=nummons;
                                   updbtv(&monster);
                                   rstbtv();
                                   for (n=0 ; nterms > n ; n++) {
                                        if (in_room(n,VDA->room)) {
                                             VDP(n)->mon[target]=0;
                                        }
                                   }
                              }
                              else {
                                   VDA->anger[target]=more_anger(VDA->monhp[target],VDA->anger[target]);
                                   tell_here();
                                   for (n=0 ; nterms > n ; n++) {
                                        if (in_room(n,VDA->room)) {
                                             VDP(n)->monhp[target]=VDA->monhp[target];
                                        }
                                   }
                                   setbtv(roombb);
                                   acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                                   room.monhp[target]=VDA->monhp[target];
                                   room.anger[target]=VDA->anger[target];
                                   updbtv(&room);
                                   rstbtv();
                              }
                         }
                         else {
                              prf(move.miss,VDA->name,VDA->monnam[target]);
                              tell_here();
                         }
                    }
                    else {
                         prfmsg(ENGMOR);
                         output(usrnum);
                    }
               }
               else {
                    prfmsg(NOMNSR,margv[1]);
                    output(usrnum);
               }
          }
          else if ((target=find_player(&chan)) == 1) {
               if (VDA->energy >= move.energy) {
                    VDA->energy-=move.energy;
                    if ((move.success+VDA->agi-VDP(chan)->agi*2) > random_between(1L,105L)) {
                         if (move.damage) {
                              damage=(int)random_between(1L,(move.damage+VDA->str*2+1))-VDP(chan)->str;
                         }
                         else {
                              damage=0;
                         }
                         if (damage < 1 && move.damage) {
                              damage=0;
                              prfmsg(MOVEFAIL,VDA->name,VDA->monnam[target]);
                         }
                         else {
                              /* the text of the move is shown with its %s as they are */
                              prf("\r%s",move.hit,VDA->name,VDP(chan)->name,spr("%d",damage));
                              prf("\r");
                         }
                         tell_here();
                         if ((VDP(chan)->hp <= damage && damage > 0) || VDP(chan)->hp < 0) {
                              prfmsg(KILLED,VDP(chan)->name,VDA->name);
                              tell_here();
                              amount=VDP(chan)->level*100;
                              prfmsg(GETEXP,spr("%ld",amount));
                              VDA->exp+=amount;
                              output(usrnum);
                              kill_player(chan);
                              gain_level();
                              save_player();
                         }
                         else {
                              setbtv(gamebb);
                              if (acqbtv(&spell,spr("2%s",strupr(move.spell)),0)) {
                                   power=random_between(1L,200L);
                                   resist=(int)random_between(1L,100L)+VDP(chan)->wis;
                                   if (power > resist) {
                                        spell_effect(chan);
                                        /* shows the name, not the text of the spell; so do cast_spell() and monster_spell() */
                                        prf("%s\r",strlen(spell.success) ? VDA->name : dfspsc,VDA->name);
                                   }
                                   else {
                                        prf("%s\r",strlen(spell.failure) ? VDA->name : dfspfl,VDA->name);
                                   }
                                   tell_room_prompt(VDP(chan)->room);
                              }
                              rstbtv();
                              VDP(chan)->hp-=damage;
                              if (is_stunned(chan)) {
                                   prfmsg(ATTWHUNC);
                                   wake_up(chan);
                              }
                              if (((VDP(chan)->maxhp*2)/3) < damage) {
                                   stun_player(chan);
                              }
                         }
                    }
                    else {
                         prf(move.miss,VDA->name,VDP(chan)->name);
                         VDA->anger[target]=more_anger(VDA->monhp[target],VDA->anger[target]);
                         tell_here();
                    }
               }
               else {
                    prfmsg(ENGMOR);
                    output(usrnum);
               }
          }
          else if (target > 1) {
               prfmsg(SPECIF);
               output(usrnum);
          }
          else {
               prfmsg(NOMOVE);
               output(usrnum);
          }
     }
     else {
          prfmsg(NHILVL,&move.key[1],move.level);
          output(usrnum);
     }
}

/* The move editor. */
void edit_moves(void)
{
     unsigned value;  /* Numeric value being processed */

     switch (usrptr->substt) {
     case MOVMNU:
          if (margc != 1) {
               prfmsg(MOVMNU);
          }
          else if (sameas(margv[0],"1")) {
               list_moves();
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=MOVSUR);
               session->flags&=~S_EDITING;
               session->flags&=~S_DELETING;
          }
          else if (sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=WHTMOV);
               session->flags&=~S_DELETING;
               session->flags|=S_EDITING;
          }
          else if (sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=MOVNAM);
               session->flags|=S_DELETING;
               session->flags&=~S_EDITING;
          }
          else if (sameas(margv[0],"x")) {
               show_main_menu();
          }
          else {
               prfmsg(MOVMNU);
          }
          break;
     case MOVSUR:
          if (!sameas(margv[0],"y")) {
               prfmsg(usrptr->substt=MOVMNU);
          }
          else {
               prfmsg(usrptr->substt=MOVNAM);
          }
          break;
     case MOVNAM:
          setbtv(gamebb);
          if (margc != 1) {
               prfmsg(ONEWRD);
               prfmsg(MOVNAM);
          }
          else if (sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=MOVMNU);
          }
          else if (strlen(margv[0]) < 3 || strlen(margv[0]) > 9) {
               prfmsg(MOVSIZ);
               prfmsg(MOVNAM);
          }
          else if (!(session->flags&S_DELETING) && !qeqbtv(spr("1%s",strupr(margv[0])),0)) {
               strcpy(vdaptr,spr("1%s",strupr(margv[0])));
               clsmask=ALL_BITS;
               prfmsg(usrptr->substt=MOVCLS);
          }
          else if ((session->flags&S_DELETING) && acqbtv(NULL,spr("1%s",strupr(margv[0])),0)) {
               delbtv();
               prfmsg(MOVEDEL);
               prfmsg(usrptr->substt=MOVMNU);
          }
          else {
               prfmsg(MOVDBL);
               prfmsg(MOVNAM);
          }
          break;
     case MOVCLS:
          if (margc == 1 && sameas(margv[0],"ALL")) {
               MOVV->classes=ALL_BITS;
               clsmask=MOVV->classes;
               prfmsg(MOVCLS);
          }
          else if (margc == 1 && sameas(margv[0],"NONE")) {
               MOVV->classes=0;
               clsmask=MOVV->classes;
               prfmsg(MOVCLS);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else if (margc == 1 && (value=atol(margv[0])) <= 24) {
               MOVV->classes^=(1L<<(value-1));
               clsmask=MOVV->classes;
               prfmsg(MOVCLS);
          }
          else if (!margc) {
               racemask=ALL_BITS;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVRAC);
               }
          }
          else {
               clsmask=MOVV->classes;
               prfmsg(MOVCLS);
          }
          break;
     case MOVRAC:
          if (margc == 1 && sameas(margv[0],"ALL")) {
               MOVV->races=ALL_BITS;
               racemask=MOVV->races;
               prfmsg(MOVRAC);
          }
          else if (margc == 1 && sameas(margv[0],"NONE")) {
               MOVV->races=0;
               racemask=MOVV->races;
               prfmsg(MOVRAC);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else if (margc == 1 && (value=atol(margv[0])) <= 24) {
               MOVV->races^=(1L<<(value-1));
               racemask=MOVV->races;
               prfmsg(MOVRAC);
          }
          else if (!margc) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVLVL);
               }
          }
          else {
               racemask=MOVV->races;
               prfmsg(MOVRAC);
          }
          break;
     case MOVLVL:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 250) {
               MOVV->level=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVSUC);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVLVL);
          }
          break;
     case MOVSUC:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 100) {
               MOVV->success=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVDMG);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVSUC);
          }
          break;
     case MOVDMG:
          if (margc == 1 && (value=atol(margv[0])) < 999) {
               MOVV->damage=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVENG);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVDMG);
          }
          break;
     case MOVENG:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 999) {
               MOVV->energy=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVABL);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVENG);
          }
          break;
     /* MOVABL is meant: that substate is set above but nothing handles it, so a new move cannot be finished */
     case MONABL:
          if (margc == 1 && inplen < 20 && inplen > 2) {
               strcpy(MOVV->spell,strupr(margv[0]));
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVHIT);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else if (!margc) {
               strcpy(MOVV->spell," ");
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    /* MOVHIT is meant */
                    prfmsg(usrptr->substt=MONHIT);
               }
          }
          else {
               prfmsg(MONABL);
          }
          break;
     case MOVHIT:
          if (inplen < 80 && inplen > 15) {
               rstrin();
               strcpy(MOVV->hit,margv[0]);
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    prfmsg(usrptr->substt=MOVMIS);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVHIT);
          }
          break;
     case MOVMIS:
          if (inplen < 80 && inplen > 15) {
               rstrin();
               strcpy(MOVV->miss,margv[0]);
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=MOVEDT);
               }
               else {
                    save_new_move();
                    prfmsg(MOVSAV);
                    prfmsg(usrptr->substt=MOVMNU);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               back_to_move_menu();
          }
          else {
               prfmsg(MOVMIS);
          }
          break;
     case WHTMOV:
          strcpy(vdaptr,strupr(spr("1%s",margv[0])));
          if (load_move()) {
               show_move_menu();
          }
          else {
               prfmsg(NOSCMV);
               prfmsg(usrptr->substt=MOVMNU);
          }
          break;
     case MOVEDT:
          if (margc == 1 && sameas(margv[0],"1")) {
               clsmask=MOVV->classes;
               prfmsg(usrptr->substt=MOVCLS);
          }
          else if (margc == 1 && sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=MOVLVL);
          }
          else if (margc == 1 && sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=MOVSUC);
          }
          else if (margc == 1 && sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=MOVDMG);
          }
          else if (margc == 1 && sameas(margv[0],"5")) {
               prfmsg(usrptr->substt=MOVENG);
          }
          else if (margc == 1 && sameas(margv[0],"6")) {
               prfmsg(usrptr->substt=MOVHIT);
          }
          else if (margc == 1 && sameas(margv[0],"7")) {
               prfmsg(usrptr->substt=MOVMIS);
          }
          else if (margc == 1 && sameas(margv[0],"8")) {
               racemask=MOVV->races;
               prfmsg(usrptr->substt=MOVRAC);
          }
          else if (margc == 1 && sameas(margv[0],"s")) {
               show_move_menu();
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=SAVCHG);
          }
          else {
               prfmsg(MOVEDT);
          }
          break;
     case SAVCHG:
          if (margc == 1 && sameas(margv[0],"y")) {
               update_move();
               prfmsg(OKSAVD);
               prfmsg(usrptr->substt=MOVMNU);
          }
          else if (margc == 1 && sameas(margv[0],"n")) {
               prfmsg(NOTSVD);
               prfmsg(usrptr->substt=MOVMNU);
          }
          else {
               prfmsg(SAVCHG);
          }
          break;
     default:
          break;
     }
     output(usrnum);
}
