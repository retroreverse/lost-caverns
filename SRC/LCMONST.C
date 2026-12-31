/* Monsters: the editor, new ones for a room, their temper and spells; also the prompt and output. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Look again, exit, buy, auto attack, prompt, attack, and the keywords of a room. */
int misc_command(void)
{
     unsigned i;
     int target;  /* Selected target */

     if (margc == 0) {
          VDA->lastroom=VDA->room;
          enter_room();
     }
     else if (margc == 1 && sameas(margv[0],"x")) {
          show_main_menu();
          save_player();
     }
     else if (sameas(margv[0],buycmd)) {
          if (margc != 2) {
               prfmsg(BUYATR);
          }
          else if (!buy_attribute()) {
               prfmsg(BUYATR);
          }
     }
     else if (sameas(margv[0],aacmd)) {
          if (VDA->rmflags&RM_PEACE) {
               VDA->flags&=~P_AUTO;
               prfmsg(NOFITERM);
          }
          else {
               VDA->flags^=P_AUTO;
               prfmsg(AUTATT,VDA->flags&P_AUTO ? "On" : "Off");
          }
     }
     else if (sameas(margv[0],"prompt")) {
          if (margc == 1) {
               othusn=usrnum;
               prfmsg(PMTHLPH);
               for (i=1 ; i < 6 ; i++) {
                    prf("\r\r%d:",i);
                    prfmsg(USRPT0+i);
               }
               prfmsg(PMTHLPF,VDA->prompt);
          }
          else if ((int)atol(margv[1]) < 0 || (int)atol(margv[1]) > 5) {
               prfmsg(PMTNOT);
          }
          else {
               VDA->prompt=atol(margv[1]);
               prfmsg(PMTCHN,VDA->prompt);
          }
     }
     else if (sameas(margv[0],acmd) || sameas(margv[0],atcmd)) {
          if (margc >= 2) {
               target=atol(margv[1])-1;
          }
          if (VDA->rmflags&RM_PEACE) {
               VDA->flags&=~P_AUTO;
               prfmsg(NOFITERM);
          }
          else if (margc >= 2 && (target > 4 || target < 0)) {
               prfmsg(NOMONS);
               target=-1;
          }
          else if (margc >= 2) {
               VDA->target=target;
          }
          else {
               target=VDA->target;
          }
          for (i=0 ; VDA->queue[i] && i < 16 ; i++) ;
          if (i < 16) {
               VDA->queue[i]=target+1;
               if (VDA->flags&P_DEBUG) {
                    prf("Put in %d:%d",i,target+1);
               }
          }
     }
     else if (room_keyword()) {
          if (VDA->room != help.newroom) {
               VDA->room=help.newroom;
               enter_room();
          }
     }
     else {
          return(0);
     }
     return(1);
}

/* The monster editor. */
void edit_monsters(void)
{
     unsigned value;  /* Numeric value being processed */
     int signedval;  /* Signedval */
     int number;  /* Record identifier */

     switch (usrptr->substt) {
     case MONMNU:
          if (margc != 1) {
               prfmsg(MONMNU);
          }
          else if (sameas(margv[0],"1")) {
               list_monsters();
          }
          else if (sameas(margv[0],"2")) {
               session->flags&=~S_EDITING;
               session->flags&=~S_DELETING;
               prfmsg(usrptr->substt=WHTMON);
          }
          else if (sameas(margv[0],"3")) {
               session->flags|=S_EDITING;
               session->flags&=~S_DELETING;
               prfmsg(usrptr->substt=MONEDT);
          }
          else if (sameas(margv[0],"4")) {
               session->flags&=~S_EDITING;
               session->flags|=S_DELETING;
               prfmsg(usrptr->substt=MONEDT);
          }
          else if (sameas(margv[0],"x")) {
               show_main_menu();
          }
          else {
               prfmsg(MONMNU);
          }
          break;
     case WHTMON:
          if (margc == 1 && inplen < 20 && inplen > 2) {
               strcpy(MONV->name,margv[0]);
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMXH);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(WHTMON);
          }
          break;
     case MONMXH:
          if (margc == 1 && (value=atol(margv[0])) > 4 && value < 32000) {
               MONV->maxhp=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNH);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONMXH);
          }
          break;
     case MONMNH:
          if (margc == 1 && (value=atol(margv[0])) > 2 && MONV->maxhp > value) {
               MONV->minhp=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONOFF);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONMNH);
          }
          break;
     case MONOFF:
          if (margc == 1 && (value=parse_dice(margv[0])) > 0 && value < 256) {
               MONV->offense=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONDEF);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONOFF);
          }
          break;
     case MONDEF:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               MONV->defense=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONCLS);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONDEF);
          }
          break;
     case MONCLS:
          if (margc == 1 && (signedval=atol(margv[0])) >= 0 && signedval < 256) {
               MONV->class=signedval;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONGRE);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONCLS);
          }
          break;
     case MONGRE:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               MONV->greed=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONALI);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONGRE);
          }
          break;
     case MONALI:
          if (margc == 1 && (value=atol(margv[0])) < 256) {
               MONV->alignment=value;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONABL);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONALI);
          }
          break;
     case MONABL:
          if (margc == 1 && inplen < 20 && inplen > 2) {
               strcpy(MONV->spell,strupr(margv[0]));
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONGLD);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else if (!margc) {
               strcpy(MONV->spell," ");
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONGLD);
               }
          }
          else {
               prfmsg(MONABL);
          }
          break;
     case MONGLD:
          if (margc == 1 && (signedval=atol(margv[0])) >= 0 && signedval < 10000) {
               MONV->gold=signedval;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=HOWAGR);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(MONGLD);
          }
          break;
     case HOWAGR:
          if (margc == 1 && (signedval=atol(margv[0])) > -1 && signedval < 11) {
               MONV->temper=signedval;
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    confirm_monster();
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    show_monster_menu();
               }
               else {
                    prfmsg(usrptr->substt=MONMNU);
               }
          }
          else {
               prfmsg(HOWAGR);
          }
          break;
     case MONSUR:
          if (margc == 1 && sameas(margv[0],"y")) {
               save_new_monster();
               prfmsg(usrptr->substt=MONMNU);
          }
          else if (margc == 1 && sameas(margv[0],"n")) {
               prfmsg(usrptr->substt=MONMNU);
          }
          else {
               confirm_monster();
          }
          break;
     case MONEDT:
          setbtv(gamebb);
          if (margc >= 2) {
               signedval=atol(margv[1]);
               value=atol(margv[0]);
          }
          if (sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=MONMNU);
          }
          else if (margc != 2) {
               prfmsg(MONEDT);
          }
          else if (session->flags&S_DELETING) {
               if (acqbtv(&monster,spr("M%3s%5s",spr("%d",signedval),spr("%d",value)),0)) {
                    delbtv();
                    prfmsg(MONDELD);
                    prfmsg(usrptr->substt=MONMNU);
               }
               else {
                    prfmsg(MONNFD);
               }
          }
          else if (acqbtv(&monster,spr("M%3s%5s",spr("%d",signedval),spr("%d",value)),0)) {
               strcpy(MONV->name,monster.name);
               MONV->number=monster.number;
               MONV->class=monster.class;
               MONV->maxhp=monster.maxhp;
               MONV->minhp=monster.minhp;
               MONV->gold=monster.gold;
               MONV->offense=monster.offense;
               MONV->defense=monster.defense;
               MONV->greed=monster.greed;
               MONV->alignment=monster.alignment;
               MONV->most=monster.most;
               MONV->temper=monster.anger;
               strcpy(MONV->spell,monster.spell);
               strcpy(MONV->desc,monster.desc);
               for (value=0 ; value < 10 ; value++) {
                    MONV->items[value]=monster.items[value];
                    MONV->chance[value]=monster.chance[value];
               }
               show_monster_menu();
          }
          else {
               prfmsg(MONNFD);
          }
          break;
     case MONEDW:
          if (margc == 1 && sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=WHTMON);
          }
          else if (margc == 1 && sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=MONMXH);
          }
          else if (margc == 1 && sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=MONMNH);
          }
          else if (margc == 1 && sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=MONOFF);
          }
          else if (margc == 1 && sameas(margv[0],"5")) {
               prfmsg(usrptr->substt=MONDEF);
          }
          else if (margc == 1 && sameas(margv[0],"6")) {
               prfmsg(usrptr->substt=MONGLD);
          }
          else if (margc == 1 && sameas(margv[0],"7")) {
               for (value=0 ; value < 10 ; value++) {
                    prf("[%d] Item Number:%d %d/100\r",value+1,MONV->items[value],MONV->chance[value]);
               }
               prfmsg(usrptr->substt=MONITW);
          }
          else if (margc == 1 && sameas(margv[0],"8")) {
               prfmsg(usrptr->substt=MONMNI);
          }
          else if (margc == 1 && sameas(margv[0],"9")) {
               bgnedt(400,MONV->desc,NULL,0,monster_edited,0);
               show_monster_menu();
          }
          else if (margc == 1 && sameas(margv[0],"A")) {
               prfmsg(usrptr->substt=HOWAGR);
          }
          else if (margc == 1 && sameas(margv[0],"B")) {
               prfmsg(usrptr->substt=MONABL);
          }
          else if (margc == 1 && sameas(margv[0],"C")) {
               prfmsg(usrptr->substt=MONGRE);
          }
          else if (margc == 1 && sameas(margv[0],"D")) {
               prfmsg(usrptr->substt=MONALI);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=MONMNU);
          }
          else if (margc == 1 && sameas(margv[0],"s")) {
               update_monster();
               prfmsg(usrptr->substt=MONMNU);
          }
          else {
               show_monster_menu();
          }
          break;
     case MONITW:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 11) {
               MONV->slot=value-1;
               prfmsg(usrptr->substt=MONITM);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               show_monster_menu();
          }
          else {
               for (value=0 ; value < 10 ; value++) {
                    prfmsg(ITMNLN,value+1,MONV->items[value],MONV->chance[value]);
               }
               prfmsg(MONITW);
          }
          break;
     case MONITM:
          if (margc == 1 && (number=atol(margv[0])) >= 0 && value < 30000) {
               MONV->items[MONV->slot]=number;
               prfmsg(usrptr->substt=WHTCHN);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               show_monster_menu();
          }
          else {
               prfmsg(MONITM);
          }
          break;
     case WHTCHN:
          if (margc == 1 && (signedval=atol(margv[0])) > 0 && signedval < 101) {
               MONV->chance[MONV->slot]=signedval;
               show_monster_menu();
          }
          else {
               prfmsg(WHTCHN);
          }
          break;
     case MONMNI:
          if (margc == 1 && (signedval=atol(margv[0])) >= 0 && signedval < 6) {
               MONV->most=signedval;
               show_monster_menu();
          }
          else {
               prfmsg(MONMNI);
          }
          break;
     }
     output(usrnum);
}

/* Put a monster of the room's class into it. */
void spawn_monster(long number)
{
     int n;
     int place;  /* Place */
     int count;  /* Number of entries */
     int i;
     int j;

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
               do {
                    n=random_between(0L,monster.maxhp+1);
                    if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",room.class),spr("%d",n)),0)) {
                         return;
                    }
                    i=0;
                    count=0;
                    while (i < 5) {
                         if (room.mon[i]) {
                              count++;
                         }
                         i++;
                    }
               } while (monster.most <= count);
               strcpy(room.monnam[place],monster.name);
               strcpy(room.monspl[place],monster.spell);
               room.monhp[place]=random_between(monster.minhp,(monster.maxhp+1));
               room.monoff[place]=monster.offense;
               room.mondef[place]=monster.defense;
               room.mon[place]=n;
               room.moncls[place]=monster.class;
               room.anger[place]=monster.anger;
               room.mongld[place+1]=random_between(monster.gold/2,monster.gold*2);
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
                                   if (in_room(n,VDP(n)->room)) {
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
               number=VDA->room;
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

/* The same with a monster of the class for unique ones. */
void spawn_unique(long number)
{
     int n;
     int place;  /* Place */
     int count;  /* Number of entries */
     int i;
     int j;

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
               acqbtv(&monster,spr("M%3sCLASS",spr("%d",UNIQUES)),0);
               do {
                    n=random_between(0L,monster.maxhp+1);
                    if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",UNIQUES),spr("%d",n)),0)) {
                         return;
                    }
                    i=0;
                    count=0;
                    while (i < 5) {
                         if (room.mon[i]) {
                              count++;
                         }
                         i++;
                    }
               } while (monster.most <= count);
               strcpy(room.monnam[place],monster.name);
               strcpy(room.monspl[place],monster.spell);
               room.monhp[place]=random_between(monster.minhp,(monster.maxhp+1));
               room.monoff[place]=monster.offense;
               room.mondef[place]=monster.defense;
               room.mon[place]=n;
               room.moncls[place]=UNIQUES;
               room.anger[place]=monster.anger;
               room.mongld[place+1]=random_between(monster.gold/2,monster.gold*2);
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
                                   if (in_room(n,VDP(n)->room)) {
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
               number=VDA->room;
               strcpy(room.key,spr("%8s",spr("%ld",number)));
               acqbtv(NULL,spr("%8s",spr("%ld",number)),0);
               updbtv(&room);
               prfmsg(NEWMONU,room.monnam[place]);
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

/* Display the monster editor choices. */
void show_monster_menu(void)
{
     prfmsg(usrptr->substt=MONEDW,MONV->shownclass,MONV->number,MONV->name,MONV->maxhp,MONV->minhp,dice_text(MONV->offense),MONV->defense,MONV->gold,MONV->most,MONV->temper,MONV->spell,MONV->greed,MONV->alignment);
}

/* Ask for confirmation of the monster entry. */
void confirm_monster(void)
{
     prfmsg(usrptr->substt=MONSUR,MONV->name,MONV->maxhp,MONV->minhp,dice_text(MONV->offense),MONV->class,MONV->gold,MONV->temper);
}

/* Enumerate monster definitions. */
void list_monsters(void)
{
     setbtv(gamebb);
     prfmsg(MONLST);
     strcpy(monster.key,"M");
     while (agtbtv(&monster,monster.key,0) && monster.key[0] == 'M') {
          if (monster.key[4] != 'C' && !sameas(monster.key,"MONSTERS")) {
               prfmsg(LSMONS,monster.number,monster.class,monster.name,monster.maxhp,monster.minhp,monster.offense,monster.defense,monster.gold);
          }
     }
}

/* Insert a new monster definition. */
void save_new_monster(void)
{
     int n;

     setbtv(gamebb);
     if (!acqbtv(&monster,spr("M%3sCLASS",spr("%d",MONV->class)),0)) {
          setmem(&monster,sizeof(monster),0);
          monster.number=MONV->class;
          strcpy(monster.key,spr("M%3sCLASS",spr("%d",monster.number)));
          monster.maxhp=1;
          n=1;
          insbtv(&monster);
     }
     else {
          monster.maxhp++;
          n=monster.maxhp;
          updbtv(&monster);
     }
     /* the class is missing */
     if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",n)),0)) {
          setmem(&monster,sizeof(monster),0);
          monster.number=n;
          strcpy(monster.key,spr("M%3s%5s",spr("%d",MONV->class),spr("%d",n)));
          strcpy(monster.name,MONV->name);
          monster.maxhp=MONV->maxhp;
          monster.minhp=MONV->minhp;
          monster.offense=MONV->offense;
          monster.defense=MONV->defense;
          monster.greed=MONV->greed;
          monster.alignment=MONV->alignment;
          monster.gold=MONV->gold;
          monster.class=MONV->class;
          monster.anger=MONV->temper;
          strcpy(monster.spell,MONV->spell);
          monster.most=3;
          insbtv(&monster);
     }
     if (acqbtv(&monster,"MONSTERS",0) && monster.class == 0) {
          curclass++;
          monster.minhp=curclass;
          updbtv(&monster);
     }
}

/* Replace the stored monster definition. */
void update_monster(void)
{
     int i;

     setbtv(gamebb);
     if (acqbtv(&monster,spr("M%3s%5s",spr("%d",MONV->class),spr("%d",MONV->number)),0)) {
          monster.number=MONV->number;
          monster.class=MONV->class;
          strcpy(monster.key,spr("M%3s%5s",spr("%d",MONV->class),spr("%d",monster.number)));
          strcpy(monster.name,MONV->name);
          monster.maxhp=MONV->maxhp;
          monster.minhp=MONV->minhp;
          monster.offense=MONV->offense;
          monster.alignment=MONV->alignment;
          monster.greed=MONV->greed;
          monster.defense=MONV->defense;
          monster.gold=MONV->gold;
          monster.most=MONV->most;
          monster.anger=MONV->temper;
          strcpy(monster.spell,MONV->spell);
          for (i=0 ; i < 10 ; i++) {
               monster.items[i]=MONV->items[i];
               monster.chance[i]=MONV->chance[i];
          }
          updbtv(&monster);
     }
}

/* Print the game prompt. */
void show_prompt(int chan)
{
     othusn=chan;
     VDP(chan)->prompted=2;
     prfmsg(USRPT0+VDP(othusn)->prompt);
}

/* If the prompt is still the last thing on the screen, write it again with the new figures. */
void refresh_prompt(int chan)
{
     int lines;  /* Lines */
     int columns;  /* Columns */

     if (is_playing(chan)) {
          if (VDP(chan)->energy < 0) {
               VDP(chan)->energy=0;
          }
          othusn=chan;
          if (VDP(chan)->prompted > 0) {
               strcpy(vdatmp,getmsg(USRPT0+VDP(chan)->prompt));
               stpans(vdatmp);
               lines=count_lines(vdatmp);
               columns=last_line_length(vdatmp);
               prf("\23\33[%dA\33[%dD",lines,columns);
               show_prompt(chan);
               output(chan);
          }
     }
}

/* Count line breaks in the output. */
int count_lines(char *text)
{
     int i;
     int count;  /* Number of entries */

     count=0;
     for (i=0 ; strlen(text) > i ; i++) {
          if (text[i] == '\r' || text[i] == '\n') {
               count++;
          }
     }
     return(count);
}

/* Measure the final line for prompt placement. */
int last_line_length(char *text)
{
     int length;  /* Length */

     length=0;
     while (*text != 0) {
          if (*text++ == '\r') {
               length=0;
          }
          else {
               length++;
          }
     }
     return(length);
}

/* The monster that hit the player also casts its spell. */
void monster_spell(int chan,int place)
{
     int power;  /* Effect strength */
     int resist;  /* Resist */

     setbtv(gamebb);
     if (acqbtv(&spell,spr("2%s",strupr(VDP(chan)->monspl[place])),0)) {
          power=random_between(1L,200L);
          resist=(int)random_between(1L,100L)+VDP(chan)->wis;
          if (power > resist) {
               spell_effect(chan);
               prf("%s\r",strlen(spell.success) ? VDP(chan)->monnam[place] : dfspsc,VDP(chan)->monnam[place]);
          }
          else {
               prf("%s\r",strlen(spell.failure) ? VDP(chan)->monnam[place] : dfspfl,VDP(chan)->monnam[place]);
          }
          tell_room_prompt(VDP(chan)->room);
     }
     rstbtv();
}

/* Increase a monster's anger. */
char more_anger(int health,char anger)
{
     if (anger) {
          if (health > 5) {
               if (anger > 1) {
                    if (anger < 9) {
                         anger++;
                    }
                    if (anger < 5) {
                         anger=5;
                    }
               }
          }
          else {
               anger=5;
          }
     }
     return(anger);
}

/* Reduce a monster's anger. */
char less_anger(int health,char anger)
{
     if (anger && health > 5 && anger > 2 && anger < 10) {
          anger--;
     }
     return(anger);
}

/* Send game output to the selected player. */
void output(int chan)
{
     outprf(chan);
     VDP(chan)->prompted--;
}
