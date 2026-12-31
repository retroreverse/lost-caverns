/* The sysops' commands. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Dispatch privileged game commands. */
int sysop_command(void)
{
     int i;
     unsigned value;  /* Numeric value being processed */
     int saved;

     if (margc != 4 && sameas(margv[0],shopadd) && hasmkey(GAMEOP)) {
          prfmsg(HOWADD);
     }
     else if (margc == 4 && sameas(margv[0],shopadd) && hasmkey(GAMEOP) && (i=atol(margv[3])) >= 0 && i < 30001 && (i=atol(margv[2])) >= 0 && i < 30001) {
          if (!(int)atol(margv[2]) && !(int)atol(margv[3])) {
               prfmsg(NOPRICES);
          }
          else {
               setbtv(gamebb);
               if (acqbtv(NULL,spr("I%5s",spr("%d",(int)atol(margv[1]))),0) && acqbtv(&shop,spr("S%5s",spr("%d",VDA->shop)),0)) {
                    for (i=0 ; shop.items[i] && i < 10 ; i++) {
                    }
                    if (i < 10) {
                         shop.items[i]=atol(margv[1]);
                         shop.buy[i]=atol(margv[2]);
                         shop.sell[i]=atol(margv[3]);
                         shop.qty[i]=10;
                         updbtv(&shop);
                         prfmsg(ITEMADD);
                    }
               }
          }
     }
     else if (margc == 1 && sameas(margv[0],shopdcmd) && hasmkey(GAMEMS)) {
          if (acqbtv(NULL,spr("S%5s",spr("%d",(VDA->room+10))),0)) {
               delbtv();
               setbtv(roombb);
               acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
               room.shop=0;
               updbtv(&room);
               rstbtv();
               prfmsg(SHPDLD);
          }
          else {
               prfmsg(NOSHDL);
          }
     }
     else if (margc == 1 && sameas(margv[0],"itemdebug")) {
          prf("\r%d\r",weight_carried());
     }
     else if (margc >= 1 && sameas(margv[0],nummcmd) && hasmkey(GAMEOP)) {
          prfmsg(HIGHMON,spr("%d",nummons));
     }
     else if (margc == 1 && sameas(margv[0],highcmd) && hasmkey(GAMEOP)) {
          prfmsg(HIGHRM,spr("%ld",highroom));
     }
     else if (margc == 1 && sameas(margv[0],showcmd) && hasmkey(GAMEOP)) {
          prfmsg(usrptr->substt=SHOWRM);
     }
     else if (margc == 1 && sameas(margv[0],wipacmd) && hasmkey(GAMEMS)) {
          cntwip=0;
          wipe_next_room();
          prfmsg(WIPEDA);
     }
     else if (margc == 1 && sameas(margv[0],wipecmd) && hasmkey(GAMEOP)) {
          wipe_room(VDA->room);
          prfmsg(WIPED);
     }
     else if (margc == 1 && sameas(margv[0],cleracmd) && hasmkey(GAMEMS)) {
          cntclr=0;
          clear_next_room();
          prfmsg(CLEARDA);
     }
     else if (margc == 1 && sameas(margv[0],clercmd) && hasmkey(GAMEOP)) {
          clear_room(VDA->room);
          prfmsg(CLEARD);
     }
     else if (margc == 1 && sameas(margv[0],"anger") && hasmkey(GAMEOP)) {
          for (i=0 ; i < 5 ; i++) {
               if (VDA->mon[i] && VDA->anger[i] > 0) {
                    VDA->anger[i]+=1;
               }
          }
          grow_angry(usrnum);
          for (value=0 ; nterms > value ; value++) {
               if (in_room(value,VDA->room) && usrnum != value) {
                    grow_angry(value);
                    for (i=0 ; i < 5 ; i++) {
                         if (VDP(value)->mon[i] && VDP(value)->anger[i] < 10) {
                              VDP(value)->anger[i]+=1;
                         }
                    }
               }
          }
          setbtv(roombb);
          acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
          for (i=0 ; i < 5 ; i++) {
          }
          /* after the loop: one monster too far */
          room.anger[i]=VDA->anger[i];
          updbtv(&room);
          rstbtv();
     }
     else if (margc == 1 && sameas(margv[0],"calm") && hasmkey(GAMEOP)) {
          for (i=0 ; i < 5 ; i++) {
               if (VDA->mon[i] && VDA->anger[i] > 0) {
                    VDA->anger[i]-=1;
               }
          }
          calm_down(usrnum);
          for (value=0 ; nterms > value ; value++) {
               if (in_room(value,VDA->room) && usrnum != value) {
                    calm_down(value);
                    for (i=0 ; i < 5 ; i++) {
                         if (VDP(value)->mon[i] && VDP(value)->anger[i] > 0) {
                              VDP(value)->anger[i]-=1;
                         }
                    }
               }
          }
          setbtv(roombb);
          acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
          for (i=0 ; i < 5 ; i++) {
          }
          room.anger[i]=VDA->anger[i];
          updbtv(&room);
          rstbtv();
     }
     else if (margc >= 1 && sameas(margv[0],warpcmd) && hasmkey(GAMEOP)) {
          if (margc == 1) {
               prfmsg(usrptr->substt=GOROOM);
          }
          else if ((value=atol(margv[1])) > 0 && value <= highroom) {
               VDA->lastroom=VDA->room;
               VDA->room=value;
               enter_room();
          }
     }
     else if (margc == 2 && sameas(margv[0],delplcmd) && hasmkey(GAMEMS)) {
          if (onsys(margv[1])) {
               prfmsg(CURPLDEL);
               output(othusn);
               clrprf();
               if (is_playing(othusn)) {
                    show_main_menu();
               }
          }
          setbtv(plyrbb);
          if (acqbtv(NULL,margv[1],0)) {
               delbtv();
               prf("\r\33[1;31mLost Caverns player deleted!\r");
          }
          else {
               prf("\r\33[1;31mNo Lost Caverns player was found with that exact USERID!\r");
          }
          rstbtv();
          delete_score(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"gold") && hasmkey(GAMEMS)) {
          VDA->gold=(int)atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"food") && hasmkey(GAMEMS)) {
          VDA->food=(int)atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"str") && hasmkey(GAMEMS)) {
          VDA->str=atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"agi") && hasmkey(GAMEMS)) {
          VDA->agi=atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"int") && hasmkey(GAMEMS)) {
          VDA->intel=atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"chr") && hasmkey(GAMEMS)) {
          VDA->chr=atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"wis") && hasmkey(GAMEMS)) {
          VDA->wis=atol(margv[1]);
     }
     else if (margc == 2 && sameas(margv[0],"con") && hasmkey(GAMEMS)) {
          VDA->con=atol(margv[1]);
     }
     else if (sameas(margv[0],dbugcmd) && hasmkey(GAMEOP)) {
          VDA->flags^=P_DEBUG;
          prfmsg(DEBUGM,VDA->flags&P_DEBUG ? "On" : "Off");
     }
     else if (sameas(margv[0],spwncmd) && hasmkey(GAMEOP)) {
          if (margc == 1) {
               spawn_monster(VDA->room);
          }
          else if (margc == 2 && sameas(margv[1],"u")) {
               spawn_unique(VDA->room);
          }
     }
     else if (sameas(margv[0],ridecmd) && hasmkey(GAMEOP)) {
          VDA->flags^=P_OVERRIDE;
          prfmsg(OVERID,VDA->flags&P_OVERRIDE ? "On" : "Off");
     }
     else if ((sameas(margv[0],"togglebank") || sameas(margv[0],"togbank") || sameas(margv[0],"putbank")) && hasmkey(GAMEMS)) {
          load_room();
          if (!room.shop) {
               room.shop=1;
               prfmsg(BNKCRT);
          }
          else if (room.shop == 1) {
               room.shop=0;
               prfmsg(BNKREM);
          }
          else {
               prfmsg(NOBANK);
          }
          update_room();
     }
     else if (margc == 1 && sameas(margv[0],editcmd) && hasmkey(GAMEOP)) {
          if (sameas(VDA->creator,usaptr->userid) || hasmkey(GAMEMS)) {
               prfmsg(usrptr->substt=WHTEDTM);
          }
          else {
               prfmsg(NOEDIT);
          }
     }
     else if (margc == 1 && sameas(margv[0],delrmcmd) && hasmkey(GAMEOP)) {
          if (!sameas(VDA->creator,usaptr->userid) && !hasmkey(GAMEMS)) {
               prfmsg(NODELRM);
          }
          else {
               setbtv(roombb);
               acqbtv(&room,spr("%8s",spr("%ld",VDA->room)),0);
               delbtv();
               rstbtv();
               for (i=0 ; nterms > i ; i++) {
                    if (in_room(i,VDA->room)) {
                         prfmsg(CURRMDEL);
                         output(i);
                         saved=usrnum;
                         curusr(i);
                         VDA->room=numopt(SPLTYP23+VDA->race,1,32000);
                         enter_room();
                         curusr(saved);
                    }
               }
          }
     }
     else if (margc == 1 && sameas(margv[0],edmdcmd) && hasmkey(GAMEOP)) {
          VDA->flags^=P_EDITMODE;
          prfmsg(EDITMD,VDA->flags&P_EDITMODE ? "On" : "Off");
     }
     else if (margc == 1 && hasmkey(GAMEMS) && (VDA->flags&P_EDITMODE) && sameas("@",margv[0])) {
          bgnedt(400,VDA->desc,NULL,0,room_edited,0);
     }
     else if (margc >= 2 && hasmkey(GAMEMS) && (VDA->flags&P_EDITMODE) && sameas("*",margv[0])) {
          rstrin();
          if (strlen(margv[0]) < 5) {
               prfmsg(TOOSHT);
          }
          else if (strlen(margv[0]) > 39) {
               prfmsg(TOOLNG);
          }
          else {
               load_room();
               strcpy(room.name,margv[1]);
               update_room();
          }
     }
     else if (margc == 2 && hasmkey(GAMEMS) && (VDA->flags&P_EDITMODE) && (sameas("cl",margv[0]) || sameas("class",margv[0]))) {
          load_room();
          room.class=atol(margv[1]);
          update_room();
     }
     else if (margc == 2 && hasmkey(GAMEOP) && (VDA->flags&P_EDITMODE) && (value=direction(margv[0]))) {
          VDA->dir=value;
          connect_room(atol(margv[1]));
     }
     else if (margc >= 1 && sameas(margv[0],shopcmd) && hasmkey(GAMEOP)) {
          if (margc == 1) {
               prfmsg(SHPINS);
          }
          else {
               rstrin();
               setbtv(gamebb);
               setmem(&shop,sizeof(shop),0);
               shop.number=(int)(VDA->room%32000)+10;
               strcpy(shop.key,spr("S%5s",spr("%d",shop.number)));
               stzcpy(shop.name,margv[1],40);
               if (acqbtv(NULL,shop.key,0)) {
                    updbtv(&shop);
                    prfmsg(SHPREN,shop.name);
               }
               else {
                    insbtv(&shop);
                    prfmsg(SHPCRT,shop.name);
               }
               setbtv(roombb);
               acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
               room.shop=(VDA->room+10);
               updbtv(&room);
               rstbtv();
          }
     }
     else {
          return(0);
     }
     return(1);
}

/* Remove the monsters of all rooms, one room at a time. */
void wipe_next_room(void)
{
     if (cntwip < highroom) {
          wipe_room(cntwip++);
          rtkick(wipecyc,wipe_next_room);
     }
     else {
          nummons=0;
          setbtv(gamebb);
          acqbtv(&monster,"MONSTERS",0);
          setmem(&monster,sizeof(monster),0);
          monster.number=0;
          strcpy(monster.key,spr("MONSTERS"));
          monster.maxhp=nummons;
          updbtv(&monster);
          rstbtv();
     }
}

/* Wipe the selected room. */
void wipe_room(long number)
{
     int count;  /* Number of entries */
     int i;

     setbtv(roombb);
     if (acqbtv(&room,spr("%8s",spr("%d",number)),0)) {
          strcpy(room.key,spr("%8s",spr("%d",number)));
          count=0;
          for (i=0 ; i < 5 ; i++) {
               if (room.mon[i] > 0) {
                    count++;
                    room.mon[i]=0;
               }
          }
          updbtv(&room);
          if (count > 0) {
               nummons-=count;
               if (nummons < 0) {
                    nummons=0;
               }
               rstbtv();
               setbtv(gamebb);
               acqbtv(&monster,"MONSTERS",0);
               setmem(&monster,sizeof(monster),0);
               monster.number=0;
               strcpy(monster.key,spr("MONSTERS"));
               monster.maxhp=nummons;
               updbtv(&monster);
               rstbtv();
          }
     }
}

/* Remove what lies in the rooms, one room at a time. */
void clear_next_room(void)
{
     if (cntclr < highroom) {
          clear_room(cntclr++);
          rtkick(wipecyc,clear_next_room);
     }
}

/* Clear the selected room. */
void clear_room(long number)
{
     int i;

     setbtv(roombb);
     if (acqbtv(&room,spr("%8s",spr("%ld",number)),0)) {
          for (i=0 ; i < 10 ; i++) {
               room.items[i]=0;
          }
          room.gold=0;
          room.food=0;
          updbtv(&room);
     }
     rstbtv();
}
