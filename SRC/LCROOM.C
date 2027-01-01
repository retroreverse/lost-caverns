/* Rooms: who hears what, looking, exits, building and entering. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Choose a target among the room's occupants. */
int pick_victim(long number)
{
     int chan;  /* Selected BBS channel */
     int best;  /* Best */

     best=-1;
     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,number) && (target_score(chan) > target_score(best) || (target_score(chan) == target_score(best) && random_between(0L,2L) == 1)) && is_visible(chan)) {
               best=chan;
          }
     }
     if (best < 0 || !in_room(best,number)) {
          return(-1);
     }
     else {
          return(best);
     }
}

/* Provoke monsters in the room. */
void anger_room(long number)
{
     int chan;  /* Selected BBS channel */
     int i;

     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,number) && !is_stunned(chan)) {
               grow_angry(chan);
               for (i=0 ; i < 5 ; i++) {
                    if (VDP(chan)->mon[i]) {
                         VDP(chan)->anger[i]=more_anger(VDP(chan)->monhp[i],VDP(chan)->anger[i]);
                    }
               }
          }
     }
}

/* Send the text to the other players in the room. */
void tell_others(long number)
{
     int chan;  /* Selected BBS channel */

     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,number) && usrnum != chan) {
               output_awake(chan);
          }
     }
     clrprf();
}

/* The same, and then their prompts. */
void tell_others_prompt(long number)
{
     int chan;  /* Selected BBS channel */

     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,number) && usrnum != chan) {
               output_awake(chan);
          }
     }
     clrprf();
     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,number) && usrnum != chan) {
               show_prompt(chan);
               output_awake(chan);
               clrprf();
          }
     }
}

/* Send output to everyone in a room. */
void tell_room(long number)
{
     if (in_room(usrnum,number)) {
          output_awake(usrnum);
     }
     tell_others(number);
}

/* Send room output and restore the prompts. */
void tell_room_prompt(long number)
{
     if (in_room(usrnum,number)) {
          output_awake(usrnum);
     }
     tell_others_prompt(number);
     show_prompt(usrnum);
     output_awake(usrnum);
     clrprf();
}

/* Deliver output in the current room. */
void tell_here(void)
{
     tell_room(VDA->room);
}

/* Notify occupants of adjacent rooms. */
void tell_neighbors(long number)
{
     int chan;  /* Selected BBS channel */

     for (chan=0 ; nterms > chan ; chan++) {
          if (is_next_to(chan,number)) {
               output_awake(chan);
          }
     }
}

/* Test whether two rooms are adjacent. */
int is_next_to(int chan,long number)
{
     int i;
     int found;  /* Matching entry located */

     found=0;
     if (is_playing(chan)) {
          for (i=0 ; i < 6 ; i++) {
               if (VDP(chan)->exits[i] == number) {
                    found=1;
               }
          }
          for (i=0 ; i < 4 ; i++) {
               if (VDP(chan)->diags[i] == number) {
                    found=1;
               }
          }
     }
     return(found);
}

/* Create the initial room in an empty database. */
void create_first_room(void)
{
     setbtv(roombb);
     if (!alebtv(&room,"9999999",0)) {
          setmem(&room,sizeof(room),0);
          room.number=1;
          strcpy(room.key,spr("%8s",spr("%ld",room.number)));
          strcpy(room.desc,getmsg(DESCRI));
          strcpy(room.name,getmsg(ROOMNA));
          insbtv(&room);
     }
     rstbtv();
}

/* Describe the room to the caller. */
void look_at_room(long number)
{
#ifdef GCWINNT
     othusp=usroff(0);
#else
     othusp=user;
#endif
     setbtv(roombb);
     setmbk(gamemb);
     if (!regist && number > 30) {
          prf("\r\33[1;31mThis copy of Lost Caverns is unregistered so only the first\r");
          prf("30 rooms may be viewed.  Once registered, you may use the game\r");
          prf("fully and see all rooms!\r");
     }
     else {
          if (VDA->blind > 0) {
               prfmsg(AREBLI);
               output(usrnum);
               return;
          }
          if (VDA->stunned > 0) {
               prfmsg(AREUNC,spr("%d",VDP(usrnum)->stunned*15));
               output(usrnum);
               return;
          }
          if (!acqbtv(&room,spr("%8s",spr("%d",number)),0)) {
               return;
          }
          show_room(room.number);
     }
}

/* Print the room description. */
void show_room_text(void)
{
     if (VDA->flags&P_VERBOSE) {
          if (hasmkey(GAMEOP)) {
               prfmsg(ROOMING2);
          }
          else {
               prfmsg(ROOMIN2);
          }
     }
     else if (hasmkey(GAMEOP)) {
          prfmsg(ROOMSHG2);
     }
     else {
          prfmsg(ROOMSH2);
     }
}

/* The room this way out of `room` leads to.  Ways are 0-9, directions 1-10. */
long exit_to(char way)
{
     if (way <= 5) {
          return(room.exits[way]);
     }
     else if (way >= 6 && way <= 9) {
          return(room.diags[way-6]);
     }
     else {
          return(0);
     }
}

/* List the room's exits. */
void show_exits(void)
{
     char way;  /* Direction of travel */
     char shown;  /* Shown */
     char count;  /* Number of entries */

     shown=1;
     count=0;
     for (way=0 ; way < 10 ; way++) {
          setbtv(roombb);
          if (exit_to(way) && !qeqbtv(spr("%8s",spr("%ld",exit_to(way))),0)) {
               if (way <= 5) {
                    room.exits[way]=0;
               }
               else if (way >= 6 && way <= 9) {
                    room.diags[way-6]=0;
               }
               update_room();
          }
          rstbtv();
          if (exit_to(way) && !(room.exitflg&HIDDEN(way))) {
               count++;
          }
     }
     if (count == 0) {
          prfmsg(NOVISEXT);
     }
     else {
          way=0;
          while (shown < count) {
               if (exit_to(way) && !(room.exitflg&HIDDEN(way))) {
                    prfmsg(SHOWEXIT,dirstg[way+1]);
                    shown++;
               }
               way++;
          }
          for (way=10 ; !exit_to(way) || (room.exitflg&HIDDEN(way)) ; way--) {
          }
          prfmsg(SHWLSXIT,dirstg[way+1]);
     }
}

/* List players present here. */
void show_players(void)
{
     char shown;  /* Shown */
     char count;  /* Number of entries */

     shown=1;
     count=0;
     prfmsg(WHOHERHD);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          if (in_room(othusn,room.number) && is_visible(othusn) && usrnum != othusn) {
               count++;
          }
     }
     if (count == 0) {
          prfmsg(PLYRNONE);
     }
     else {
          othusn=0;
          while (shown < count) {
               if (in_room(othusn,room.number) && is_visible(othusn) && usrnum != othusn) {
                    prfmsg(SHOWPLYR);
                    shown++;
               }
               othusn++;
          }
          othusn=nterms-1;
          while (!in_room(othusn,room.number) || !is_visible(othusn) || usrnum == othusn) {
               othusn--;
          }
          prfmsg(SHWLSPYR);
     }
}

/* List players in the specified room. */
int show_players_in(long number)
{
     int count;  /* Number of entries */
     int shown;  /* Shown */

     shown=1;
     count=0;
     /* the loop is empty: only the channel after the last is looked at */
     for (othusn=0 ; othusn < nterms ; othusn++) {
     }
     if (in_room(othusn,number) && is_visible(othusn) && usrnum != othusn) {
          count++;
     }
     if (!count) {
          return(0);
     }
     else {
          othusn=0;
          while (shown < count) {
               if (in_room(othusn,number) && is_visible(othusn) && usrnum != othusn) {
                    prfmsg(SHOWPLYR);
                    shown++;
               }
               othusn++;
          }
          othusn=nterms-1;
          while (!in_room(othusn,number) || !is_visible(othusn) || usrnum == othusn) {
               othusn--;
          }
          prfmsg(SHWLSPYD);
          return(count);
     }
}

/* Describe neighboring rooms. */
void show_neighbors(void)
{
     int way;  /* Direction of travel */
     int count;  /* Number of entries */

     for (way=0 ; way < 10 ; way++) {
          if (exit_to(way) && !(room.exitflg&HIDDEN(way))) {
               if ((count=show_players_in(exit_to(way))) > 0) {
                    prfmsg(PYRINDIR,(count > 1 ? "are" : "is"),dirstg[way+1]);
               }
          }
     }
}

/* Display the selected room. */
void show_room(long number)
{
     int i;

     show_room_text();
     show_exits();
     show_players();
     show_neighbors();
     if (!VDA->blind && !VDA->stunned) {
          output(usrnum);
          clrprf();
          for (i=0 ; i < 5 ; i++) {
               if (room.mon[i]) {
                    prfmsg(MONSTR,i+1,room.monnam[i]);
               }
          }
          if (room.flags&RM_LOCKERS) {
               prfmsg(LOKRHERE);
          }
          if (room.shop == 1) {
               prfmsg(ISBANK);
          }
          else if (room.shop >= 10 && load_shop()) {
               prfmsg(ISSHOP,"a Shop",VDA->shpname);
          }
     }
     prf("\r");
     setbtv(gamebb);
     for (i=0 ; i < 10 ; i++) {
          if (room.items[i] && acqbtv(&item,spr("I%5s",spr("%d",room.items[i])),0)) {
               prf("(%d) %s  ",i+1,item.name);
          }
     }
     if (VDA->room != number && hasmkey(GAMEOP)) {
          prfmsg(SHTRMI,VDA->room);
     }
     output(usrnum);
}

/* Translate a direction into an exit index. */
int direction(char *word)
{
     if (sameas(word,"n") || sameas(word,"north")) {
          return(1);
     }
     else if (sameas(word,"s") || sameas(word,"south")) {
          return(2);
     }
     else if (sameas(word,"e") || sameas(word,"east")) {
          return(3);
     }
     else if (sameas(word,"w") || sameas(word,"west")) {
          return(4);
     }
     else if (sameas(word,"u") || sameas(word,"up")) {
          return(5);
     }
     else if (sameas(word,"d") || sameas(word,"down")) {
          return(6);
     }
     else if (sameas(word,"nw") || sameas(word,"northwest")) {
          return(8);
     }
     else if (sameas(word,"ne") || sameas(word,"northeast")) {
          return(7);
     }
     else if (sameas(word,"sw") || sameas(word,"southwest")) {
          return(10);
     }
     else if (sameas(word,"se") || sameas(word,"southeast")) {
          return(9);
     }
     return(0);
}

/* Resolve the destination of a move. */
long next_room(void)
{
     if (VDA->dir >= 1 && VDA->dir <= 6) {
          return(VDA->exits[VDA->dir-1]);
     }
     else if (VDA->dir >= 7 && VDA->dir <= 10) {
          return(VDA->diags[VDA->dir-7]);
     }
     else {
          return(0);
     }
}

/* The exit in the player's direction now leads to this room. */
void connect_room(long number)
{
     int chan;  /* Selected BBS channel */

     for (chan=0 ; nterms > chan ; chan++) {
          if (in_room(chan,VDA->room)) {
               if (VDA->dir >= 1 && VDA->dir <= 6) {
                    VDP(chan)->exits[VDA->dir-1]=number;
               }
               else if (VDA->dir >= 7 && VDA->dir <= 10) {
                    VDP(chan)->diags[VDA->dir-7]=number;
               }
          }
     }
     if (VDA->dir >= 1 && VDA->dir <= 6) {
          room.exits[VDA->dir-1]=number;
     }
     else if (VDA->dir >= 7 && VDA->dir <= 10) {
          room.diags[VDA->dir-7]=number;
     }
     update_room();
     clear_room_copy();
     if (!(VDA->flags&P_EDITING)) {
          turn_around();
          if (VDA->dir >= 1 && VDA->dir <= 6) {
               VDA->exits[VDA->dir-1]=VDA->room;
          }
          else if (VDA->dir >= 7 && VDA->dir <= 10) {
               VDA->diags[VDA->dir-7]=VDA->room;
          }
          VDA->room=number;
     }
     output(usrnum);
}

/* Find an unused exit slot. */
void next_free_exit(void)
{
     do {
          VDA->dir++;
          if (!next_room()) {
               return;
          }
     } while (VDA->dir < 11);
}

/* Reverse the direction of travel. */
void turn_around(void)
{
     VDA->dir=opposite(VDA->dir);
}

/* Look up the opposite direction. */
int opposite(int dir)
{
     switch (dir) {
     case 1:
     case 3:
     case 5:
     case 8:
          return(dir+1);
     case 2:
     case 4:
     case 6:
     case 9:
          return(dir-1);
     case 7:
          return(dir+3);
     case 10:
          return(dir-3);
     default:
          return(0);
     }
}

/* Find the direction leading to a room. */
int direction_to(long number)
{
     int i;

     if (number) {
          for (i=0 ; i < 6 ; i++) {
               if (VDA->exits[i] == number) {
                    return(i+1);
               }
          }
          for (i=0 ; i < 4 ; i++) {
               if (VDA->diags[i] == number) {
                    return(i+7);
               }
          }
     }
     return(0);
}

/* Process changes to room exits. */
void edit_exits(void)
{
     unsigned value;  /* Numeric value being processed */
     int i;
     long number;  /* Record identifier */
     long saved;
     char name[6];  /* Display name */
     long ways[6];  /* Ways */
     long diagways[4];  /* Diagways */

     switch (usrptr->substt) {
     case ROOMDIR:
          if (!inplen) {
               prfmsg(OKZERO);
          }
          else if ((margc == 1 && sameas(margv[0],".")) || sameas(margv[0],"walls")) {
               if (VDA->flags&P_EDITING) {
                    connect_room(0L);
                    load_room();
                    prfmsg(usrptr->substt=WHTEDTM1);
               }
               else {
                    prfmsg(usrptr->substt=ENTDES);
               }
               break;
          }
          else if (margc == 1 && (number=atol(margv[0])) > 0 && number < 100000) {
               connect_room(number);
               prfmsg(OKFINE);
          }
          else if (margc == 1) {
               prfmsg(INVRMNUM);
               prfmsg(ROOMDIR);
               break;
          }
          else {
               connect_room(0L);
               prfmsg(OKFINE);
          }
          if (VDA->flags&P_EDITING) {
               load_room();
               prfmsg(usrptr->substt=WHTEDTM1);
               update_room();
          }
          else {
               next_free_exit();
               if (VDA->dir >= 11) {
                    prfmsg(usrptr->substt=ENTDES);
               }
               else {
                    prfmsg(ROOMDIR);
               }
          }
          break;
     case GOROOM:
          if ((value=atol(margv[0])) > 0 && value <= highroom) {
               VDA->lastroom=VDA->room;
               VDA->room=value;
          }
          else {
               VDA->lastroom=VDA->room;
          }
          enter_room();
          break;
     case SHOWRM:
          if ((value=atol(margv[0])) > 0 && value <= highroom) {
               saved=VDA->room;
               VDA->lastroom=VDA->room=value;
               load_room();
               prfmsg(SHWRM1,spr("%ld",room.number),room.name,room.creator);
               number=VDA->room;
               for (i=0 ; i < 6 ; i++) {
                    ways[i]=VDA->exits[i];
               }
               for (i=0 ; i < 4 ; i++) {
                    diagways[i]=VDA->diags[i];
               }
               for (i=0 ; i < 6 ; i++) {
                    strcpy(name,shtstg[i+1]);
                    VDA->room=ways[i];
                    if (load_room()) {
                         prfmsg(SHWRM2,name,spr("%ld",VDA->room),spr("%ld",VDA->exits[0]),spr("%ld",VDA->exits[1]));
                         prfmsg(SHWRM2A,spr("%ld",VDA->exits[2]),spr("%ld",VDA->exits[3]),spr("%ld",VDA->exits[4]),spr("%ld",VDA->exits[5]));
                         prfmsg(SHWRM2B,spr("%ld",VDA->diags[0]),spr("%ld",VDA->diags[1]),spr("%ld",VDA->diags[2]),spr("%ld",VDA->diags[3]));
                    }
               }
               for (i=6 ; i < 10 ; i++) {
                    strcpy(name,shtstg[i+1]);
                    VDA->room=diagways[i-6];
                    if (load_room()) {
                         prfmsg(SHWRM2,name,spr("%ld",VDA->room),spr("%ld",VDA->exits[0]),spr("%ld",VDA->exits[1]));
                         prfmsg(SHWRM2A,spr("%ld",VDA->exits[2]),spr("%ld",VDA->exits[3]),spr("%ld",VDA->exits[4]),spr("%ld",VDA->exits[5]));
                         prfmsg(SHWRM2B,spr("%ld",VDA->diags[0]),spr("%ld",VDA->diags[1]),spr("%ld",VDA->diags[2]),spr("%ld",VDA->diags[3]));
                    }
               }
               VDA->room=number;
               load_room();
               prfmsg(SHWRM3,VDA->desc);
               prfmsg(usrptr->substt=GAMPRM);
               show_prompt(usrnum);
               VDA->room=saved;
               load_room();
          }
          else {
               prfmsg(NOROOM);
               prfmsg(usrptr->substt=GAMPRM);
          }
          break;
     }
     output(usrnum);
}

/* Move the player through a warp. */
void warp(void)
{
     long number;  /* Record identifier */

     setbtv(roombb);
     if (!acqbtv(NULL,spr("%8s",spr("%ld",room.warp)),0) || !room.warp) {
          while (!acqbtv(NULL,spr("%8s",spr("%ld",(number=random_between(1L,highroom)))),0)) {
               room.warp=number;
          }
     }
     if (VDA->flags&P_WARPED) {
          VDA->room=numopt(SPLTYP23+VDA->race,1,32000);
     }
     else {
          VDA->room=room.warp;
          VDA->flags^=P_WARPED;
     }
     if (room.exitflg&EXIT_WARP) {
          if (strlen(room.okmsg) > 0) {
               prfmsg(DENYMS,room.okmsg);
          }
          else {
               prfmsg(DEFWRP);
          }
          output(usrnum);
     }
     enter_room();
}

/* Finish editing the room. */
LC_INT room_edited(LC_INT quit)
{
     usrptr->state=chrstt;
     if (quit != 256) {
          save_room();
     }
     enter_room();
     return(1);
}

/* Read the selected room record. */
int load_room(void)
{
     setbtv(roombb);
     if (acqbtv(&room,spr("%8s",spr("%ld",VDA->room)),0)) {
          movmem(&room.number,vdaptr,ROOMCOPY);
          VDA->rmflags=room.flags;
          rstbtv();
          return(1);
     }
     else {
          rstbtv();
          return(0);
     }
}

/* Go into the room the player's record names, or back if that is not allowed. */
void enter_room(void)
{
     int i;
     int j;
     int found;  /* Matching entry located */
     int exists;  /* Presence of each required file */

     i=0;
#ifdef GCWINNT
     othusp=usroff(0);
#else
     othusp=user;
#endif
     setmbk(gamemb);
     exists=load_room();
     if (room.number == 1 || (VDA->flags&P_OVERRIDE)) {
          room.exitflg&=~EXIT_WARP;
          room.minlvl=room.reqitem=room.open=room.close=0;
     }
     if (!exists) {
          prfmsg(UNDRCS);
          output(usrnum);
          VDA->room=VDA->lastroom;
          enter_room();
     }
     else if (!room_is_open()) {
          prfmsg(TIMOPE,nctime(room.open));
          prfmsg(TIMCLO,nctime(room.close));
          output(usrnum);
          VDA->room=VDA->lastroom;
          enter_room();
     }
     else if ((room.exitflg&EXIT_WARP) && !room.minlvl && !room.reqitem) {
          warp();
     }
     else if ((room.exitflg&EXIT_WARP) && !has_item(room.reqitem)) {
          if (strlen(room.nomsg) > 0) {
               prfmsg(DENYMS,room.nomsg);
          }
          else {
               prfmsg(DEFDNWP);
          }
          if (VDA->level < room.minlvl) {
               prfmsg(RMLVLM);
          }
          output(usrnum);
          i=1;
     }
     else if ((room.exitflg&EXIT_WARP) && VDA->level < room.minlvl) {
          if (strlen(room.nomsg) > 0) {
               prfmsg(DENYMS,room.nomsg);
          }
          else {
               prfmsg(RMLVLM);
          }
          output(usrnum);
          i=1;
     }
     else if (!has_item(room.reqitem)) {
          if (strlen(room.nomsg) > 0) {
               prfmsg(DENYMS,room.nomsg);
          }
          else {
               prfmsg(DEFDNY);
          }
          if (VDA->level < room.minlvl) {
               prfmsg(RMLVLM);
          }
          VDA->room=VDA->lastroom;
          enter_room();
     }
     else if (VDA->level < room.minlvl) {
          if (strlen(room.nomsg) > 0) {
               prfmsg(DENYMS,room.nomsg);
          }
          else {
               prfmsg(RMLVLM);
          }
          VDA->room=VDA->lastroom;
          enter_room();
     }
     else if (room.exitflg&EXIT_WARP) {
          warp();
     }
     else {
          i=1;
     }
     if (i) {
          VDA->flags&=~P_WARPED;
          VDA->rmgold=room.gold;
          VDA->rmfood=room.food;
          for (i=0 ; i < 10 ; i++) {
               VDA->items[i]=room.items[i];
          }
          i=0;
          found=0;
          while (nterms > i && !found) {
               if (usrnum != i && in_room(i,VDA->room)) {
                    found=1;
                    for (j=0 ; j < 5 ; j++) {
                         VDA->mon[j]=VDP(i)->mon[j];
                         strcpy(VDA->monnam[j],VDP(i)->monnam[j]);
                         strcpy(VDA->monspl[j],VDP(i)->monspl[j]);
                         VDA->monhp[j]=VDP(i)->monhp[j];
                         VDA->monoff[j]=VDP(i)->monoff[j];
                         VDA->mondef[j]=VDP(i)->mondef[j];
                    }
               }
               i++;
          }
          if (!found) {
               for (i=0 ; i < 5 ; i++) {
                    VDA->mon[i]=room.mon[i];
                    strcpy(VDA->monnam[i],room.monnam[i]);
                    strcpy(VDA->monspl[i],room.monspl[i]);
                    VDA->monhp[i]=room.monhp[i];
                    VDA->monoff[i]=room.monoff[i];
                    VDA->mondef[i]=room.mondef[i];
                    VDA->moncls[i]=room.moncls[i];
               }
          }
          look_at_room(VDA->room);
     }
     if (VDA->lastroom != VDA->room) {
          announce_walk();
          if (VDA->rmflags&RM_TRAP) {
               VDA->hp-=(int)random_between(1L,numopt(LCTRAPDM,5,500));
               prfmsg(YOUTRAPD);
               if (VDA->hp < 0) {
                    kill_player(usrnum);
               }
               else if (VDA->hp < (VDA->maxhp/3)) {
                    stun_player(usrnum);
               }
          }
     }
     if (usrptr->substt != GAMPRM) {
          prfmsg(usrptr->substt=GAMPRM);
          show_prompt(usrnum);
     }
}
