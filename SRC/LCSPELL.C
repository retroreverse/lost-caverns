/* Spells: the editor, casting and what they do. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Process spell editor input. */
void edit_spells(void)
{
     int value;  /* Numeric value being processed */
     unsigned number;  /* Record identifier */

     switch (usrptr->substt) {
     case SPLMNU:
          if (margc != 1) {
               prfmsg(SPLMNU);
          }
          else if (sameas(margv[0],"1")) {
               list_spells();
               prf("\r\r");
               prfmsg(SPLMNU);
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=CRTSPL);
          }
          else if (sameas(margv[0],"3")) {
               session->flags|=S_EDITING;
               prfmsg(usrptr->substt=EDTSPL);
               btumil(usrnum,11);
          }
          else if (sameas(margv[0],"4")) {
               session->flags&=~S_EDITING;
               prfmsg(usrptr->substt=DELSPL);
               btumil(usrnum,110);
          }
          else if (sameas(margv[0],"X")) {
               session->flags&=~S_EDITING;
               usrptr->substt=GAMMNU;
               show_main_menu();
          }
          break;
     case CRTSPL:
          if (margc == 1 && sameto("y",margv[0])) {
               prfmsg(usrptr->substt=SPLNAM);
          }
          else {
               prfmsg(usrptr->substt=SPLMNU);
          }
          break;
     case SPLNAM:
          if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=SPLMNU);
          }
          else if (margc != 1 || (value=strlen(margv[0])) <= 3 || value >= 11) {
               prfmsg(SPLNAM);
          }
          else {
               strcpy(vdaptr,spr("2%s",strupr(margv[0])));
               prfmsg(usrptr->substt=SPLCLS);
               SPLV->classes=clsmask=ALL_BITS;
          }
          break;
     case SPLCLS:
          if (margc == 1 && sameas(margv[0],"ALL")) {
               SPLV->classes=ALL_BITS;
               clsmask=SPLV->classes;
               prfmsg(SPLCLS);
          }
          else if (margc == 1 && sameas(margv[0],"NONE")) {
               SPLV->classes=0;
               clsmask=SPLV->classes;
               prfmsg(SPLCLS);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else if (margc == 1 && (number=atol(margv[0])) <= 24) {
               SPLV->classes^=(1L<<(number-1));
               clsmask=SPLV->classes;
               prfmsg(SPLCLS);
          }
          else if (!margc) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLLVL);
               }
          }
          else {
               clsmask=SPLV->classes;
               prfmsg(SPLCLS);
          }
          break;
     case SPLLVL:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               SPLV->level=value;
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else {
               SPLV->level=0;
          }
          if (session->flags&S_EDITING) {
               prfmsg(usrptr->substt=SPLEDT);
          }
          else {
               prfmsg(usrptr->substt=SPLMGC);
          }
          break;
     case SPLMGC:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               SPLV->energy=value;
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else {
               SPLV->energy=0;
          }
          if (session->flags&S_EDITING) {
               prfmsg(usrptr->substt=SPLEDT);
          }
          else {
               prfmsg(SPLREQ);
               session->slot=0;
               prfmsg(usrptr->substt=SPLITM,session->slot+1);
               setmem(SPLV->items,16,0);
               SPLV->consumed=0;
          }
          break;
     case SPLITM:
          if (!margc) {
               if (session->flags&S_EDITING) {
                    SPLV->items[session->slot]=0;
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLSUC);
                    btumil(usrnum,79);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else if ((number=atol(margv[0])) > 0 && number < 65000) {
               SPLV->items[session->slot]=number;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPITDS);
               }
          }
          else {
               prfmsg(SPLITM,session->slot+1);
          }
          break;
     case SPITDS:
          if (margc == 1 && sameto("y",margv[0])) {
               SPLV->consumed|=(1<<(session->slot-1));
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=SPLMNU);
               break;
          }
          if (session->slot == 7) {
               prfmsg(usrptr->substt=SPLSUC);
               btumil(usrnum,79);
          }
          else {
               prfmsg(usrptr->substt=SPLITM,++session->slot+1);
          }
          break;
     case SPLSUC:
          rstrin();
          if (!margc) {
               setmem(SPLV->success,80,0);
               prfmsg(usrptr->substt=SPLFAL);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=SPLMNU);
          }
          else {
               strcpy(SPLV->success,margv[0]);
               prfmsg(usrptr->substt=SPLFAL);
          }
          break;
     case SPLFAL:
          rstrin();
          if (!margc) {
               setmem(SPLV->failure,80,0);
               prfmsg(usrptr->substt=SPLRNG);
               btumil(usrnum,255);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=SPLMNU);
          }
          else {
               strcpy(SPLV->failure,margv[0]);
               prfmsg(usrptr->substt=SPLRNG);
               btumil(usrnum,255);
          }
          break;
     case SPLRNG:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 6) {
               SPLV->range=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPELLT);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else {
               prfmsg(SPLRNG);
          }
          break;
     case SPELLT:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 24) {
               SPLV->type=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLPOT);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else {
               prfmsg(SPELLT);
          }
          break;
     case SPLPOT:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 255) {
               SPLV->power=value;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    save_spell();
                    prfmsg(OKSPLS);
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=SPLEDT);
               }
               else {
                    prfmsg(usrptr->substt=SPLMNU);
               }
          }
          else {
               prfmsg(SPLPOT);
          }
          break;
     case DELSPL:
          setbtv(gamebb);
          if (margc == 1 && acqbtv(NULL,strupr(spr("2%s",margv[0])),0)) {
               delbtv();
               prfmsg(OKSPDL);
          }
          else {
               prfmsg(NOSSPL);
          }
          prfmsg(usrptr->substt=SPLMNU);
          break;
     case EDTSPL:
          setbtv(gamebb);
          if (margc == 1) {
               if (acqbtv(vdaptr,strupr(spr("2%s",margv[0])),0)) {
                    prfmsg(usrptr->substt=SPLEDT);
                    rstbtv();
               }
               else if (sameas(margv[0],"x")) {
                    prfmsg(usrptr->substt=SPLMNU);
                    rstbtv();
               }
               else {
                    prfmsg(NOSSPL);
                    prfmsg(EDTSPL);
                    rstbtv();
               }
          }
          else {
               prfmsg(EDTSPL);
               rstbtv();
          }
          break;
     case SPLEDT:
          if (margc == 1) {
               if (sameas(margv[0],"x")) {
                    prfmsg(usrptr->substt=SPLMNU);
                    save_spell();
               }
               else if (sameas(margv[0],"l")) {
                    prfmsg(usrptr->substt=SPLLVL);
               }
               else if (sameas(margv[0],"m")) {
                    prfmsg(usrptr->substt=SPLMGC);
               }
               else if (sameas(margv[0],"r")) {
                    prfmsg(usrptr->substt=SPLRNG);
               }
               else if (sameas(margv[0],"p")) {
                    prfmsg(usrptr->substt=SPLPOT);
               }
               else if (sameas(margv[0],"c")) {
                    clsmask=SPLV->classes;
                    prfmsg(usrptr->substt=SPLCLS);
               }
               else if (margv[0][0] == '!' && (value=atol(&margv[0][1])) >= 1 && value <= 8) {
                    SPLV->consumed^=(1L<<(value-1));
                    prfmsg(SPLEDT);
               }
               else if ((value=atol(margv[0])) >= 1 && value <= 8) {
                    session->slot=value-1;
                    prfmsg(usrptr->substt=SPLITM,value);
               }
               else {
                    prfmsg(SPLEDT);
               }
          }
          else {
               prfmsg(SPLEDT);
          }
          break;
     }
     output(usrnum);
}

/* Parse a request to cast a spell. */
int cast_command(void)
{
     if (margc >= 1 && sameas(margv[0],castcmd)) {
          setbtv(gamebb);
          if (margc == 1) {
               prfmsg(HWCAST);
          }
          else if (strlen(margv[1]) < 11 && acqbtv(&spell,spr("2%s",strupr(margv[1])),0) && can_cast()) {
               cast_spell();
          }
          else {
               prfmsg(NSSSPL);
          }
          rstbtv();
     }
     else {
          return(0);
     }
     return(1);
}

/* Resolve a cast against the selected target. */
void cast_spell(void)
{
     int power;  /* Effect strength */
     int resist;  /* Resist */
     char dir;  /* Direction of travel */
     long number;  /* Record identifier */
     unsigned found;  /* Matching entry located */
     int chan;  /* Selected BBS channel */

     switch (spell.range) {
     case 1:
          power=random_between(1L,100L);
          power+=power*VDA->wis/100;
          if (numopt(SPLSLF,20,80) < power) {
               spell_effect(usrnum);
               prf("\r%s\r",strlen(spell.success) > 0 ? VDA->name : dfspsc,VDA->name);
          }
          else {
               prf("\r%s\r",strlen(spell.failure) > 0 ? VDA->name : dfspfl,VDA->name);
          }
          tell_here();
          break;
     case 2:
          if (margc > 2 && (found=find_player_word(&chan,2)) == 1) {
               power=(int)random_between(1L,100L)+VDA->wis;
               resist=(int)random_between(1L,100L)+VDP(chan)->wis;
               if (power > resist) {
                    spell_effect(chan);
                    prf("%s\r",strlen(spell.success) > 0 ? VDA->name : dfspsc,VDA->name);
               }
               else {
                    prf("%s\r",strlen(spell.failure) > 0 ? VDA->name : dfspfl,VDA->name);
               }
               tell_here();
          }
          else if (found > 1) {
               prfmsg(SPECIF);
          }
          else {
               prfmsg(NOMOVE);
          }
          break;
     case 3:
     case 4:
          if (margc > 2 && spell.range == 4) {
               if ((dir=direction(margv[1])) >= 1 && dir <= 6) {
                    number=VDA->exits[dir-1];
               }
               else if (dir >= 7 && dir <= 10) {
                    number=VDA->diags[dir-7];
               }
               else {
                    number=0;
               }
          }
          else {
               number=VDA->room;
          }
          if (!number) {
               prfmsg(NODIRECT);
          }
          else {
               for (othusn=0 ; othusn < nterms ; othusn++) {
                    if (usrnum != othusn && in_room(othusn,number)) {
                         power=(int)random_between(1L,100L)+VDA->wis;
                         resist=(int)random_between(1L,100L)+VDP(othusn)->wis;
                         if (power > resist) {
                              spell_effect(othusn);
                              prf("%s\r",strlen(spell.success) > 0 ? VDA->name : dfspsc,VDA->name);
                         }
                         else {
                              prf("%s\r",strlen(spell.failure) > 0 ? VDA->name : dfspsc,VDA->name);
                         }
                         tell_here();
                    }
               }
          }
          break;
     case 5:
          for (othusn=0 ; othusn < nterms ; othusn++) {
               if (usrnum != othusn && is_playing(othusn)) {
                    power=(int)random_between(1L,100L)+VDA->wis;
                    resist=(int)random_between(1L,100L)+VDP(othusn)->wis;
                    if (power > resist) {
                         spell_effect(othusn);
                         prf("%s\r",strlen(spell.success) > 0 ? VDA->name : dfspsc,VDA->name);
                    }
                    else {
                         prf("%s\r",strlen(spell.failure) > 0 ? VDA->name : dfspfl,VDA->name);
                    }
                    tell_here();
               }
          }
          break;
     default:
          shocst("Illegal Spell Range Error #1!","Call Cheersoft for help!");
          prf("Illegal Spell Range Error #1, report to sysop!\r");
     }
}

/* Check the requirements for casting. */
int can_cast(void)
{
     if ((spell.classes&(long)(1<<VDA->class)) && VDA->level >= spell.level && use_components()) {
          return(1);
     }
     return(0);
}

/* What `spell` does to the player.  Case 19 falls into 20, so a spell that hurts also makes an item. */
void spell_effect(int chan)
{
     int i;
     int count;  /* Number of entries */
     int power;  /* Effect strength */
     int place;  /* Place */
     int slot;  /* Selected table position */
     int n;
     long number;  /* Record identifier */

     power=random_between(1L,spell.power);
     switch (spell.type) {
     case 1:
          VDP(chan)->invis=power;
          prfmsg(YOUINV);
          break;
     case 2:
          remove_bonuses(chan);
          if (spell.power > 24) {
               power=random_between(1L,spell.power);
          }
          else {
               power=spell.power;
          }
          VDP(chan)->class=power;
          prfmsg(YOUCON,classes[VDP(chan)->class]);
          add_bonuses(chan);
          break;
     case 3:
          add_bonuses(chan);
          if (spell.power > 24) {
               power=random_between(1L,spell.power);
          }
          else {
               power=spell.power;
          }
          VDP(chan)->race=power;
          prfmsg(YOUMOR,races[VDP(chan)->race]);
          add_bonuses(chan);
          break;
     case 4:
          remove_bonuses(chan);
          if (spell.power < 4) {
               power=spell.power;
          }
          if (!(power%3)) {
               VDP(chan)->sex='M';
          }
          else if (power%3 == 1) {
               VDP(chan)->sex='F';
          }
          else {
               VDP(chan)->sex='O';
          }
          remove_bonuses(chan);
          break;
     case 5:
          i=0;
          place=0;
          while (i < 20 && !place) {
               if (VDP(chan)->sack[i]) {
                    place=i;
               }
               i++;
          }
          if (place > 19 || i > 19) {
               prfmsg(NOITMD);
          }
          else {
               slot=0;
               while (VDP(chan)->items[slot] && slot < 10) {
                    slot++;
               }
               if (slot < 10) {
                    setbtv(roombb);
                    VDP(chan)->items[slot]=VDP(chan)->sack[place];
                    VDP(chan)->sack[place]=0;
                    /* room keys are 8 wide: never found */
                    acqbtv(&room,spr("%5s",spr("%d",VDP(chan)->room)),0);
                    room.items[slot]=VDP(chan)->items[slot];
                    updbtv(&room);
                    rstbtv();
                    for (n=0 ; nterms > n ; n++) {
                         if (in_room(n,VDP(chan)->room)) {
                              VDP(n)->items[slot]=VDP(chan)->items[slot];
                         }
                    }
                    prfmsg(DROPPED);
               }
               else {
                    prfmsg(NODROP);
               }
          }
          output(usrnum);
          break;
     case 6:
          VDP(chan)->paralyzed=power;
          prfmsg(YOUPAR);
          break;
     case 7:
          i=usrnum;
          if (VDP(chan)->room == VDP(usrnum)->room) {
               curusr(chan);
               room.warp=0;
               warp();
               curusr(i);
               break;
          }
          VDP(chan)->room=VDP(usrnum)->room;
          curusr(chan);
          enter_room();
          curusr(i);
          break;
     case 8:
          VDP(chan)->hp+=power;
          if (VDP(chan)->hp > VDP(chan)->maxhp) {
               VDP(chan)->hp=VDP(chan)->maxhp;
          }
          for (slot=0 ; (power/20) > slot ; slot++) {
               blindness_fades(chan);
               deafness_fades(chan);
               calm_down(chan);
               if (is_stunned(chan) && !is_dying(chan)) {
                    wake_up(chan);
               }
               recover_energy(chan);
          }
          break;
     case 9:
          VDP(chan)->flags|=P_POISONED;
          prfmsg(YOUPOS);
          break;
     case 10:
          VDP(chan)->flags&=~P_POISONED;
          prfmsg(YOUCUR);
          break;
     case 11:
          VDP(chan)->flags|=P_DIZZY;
          prfmsg(YOUDIZ);
          break;
     case 12:
          VDP(chan)->energy-=power;
          prfmsg(YOUTIR);
          break;
     case 13:
          spawn_monster(VDP(chan)->room);
          break;
     case 14:
          VDP(chan)->blind=power;
          prfmsg(YOUBLI);
          break;
     case 15:
          VDP(chan)->deaf=power;
          prfmsg(YOUDEF);
          break;
     case 16:
          if (margc != 3) {
               break;
          }
          rstrin();
          strcpy(VDP(chan)->name,margv[2]);
          prfmsg(YOUREN,VDP(chan)->name);
          break;
     case 17:
          i=usrnum;
          curusr(chan);
          usrptr->substt=GAMMNU;
          prfmsg(YOUEXI);
          curusr(i);
          break;
     case 18:
          i=usrnum;
          curusr(chan);
          byenow(YOULOF);
          curusr(i);
          break;
     case 19:
          VDP(chan)->hp-=power;
          if (VDP(chan)->hp > 0) {
               prfmsg(YOUFEL);
               if (((VDP(chan)->maxhp*2)/3) < power) {
                    stun_player(chan);
               }
          }
          else {
               prfmsg(YOUKIL);
               output(chan);
               kill_player(chan);
               break;
          }
     case 20:
          i=usrnum;
          curusr(chan);
          slot=0;
          while (VDP(chan)->items[slot] && slot < 10) {
               slot++;
          }
          if (slot < 10) {
               VDP(chan)->items[slot]=spell.power;
               setbtv(gamebb);
               if (!acqbtv(&item,spr("I%5s",spr("%d",VDP(chan)->items[slot])),0)) {
                    prfmsg(NSITEMA);
                    VDP(chan)->items[slot]=0;
                    output(chan);
                    clrprf();
                    rstbtv();
               }
               else {
                    prfmsg(ITMAKE,item.name);
                    rstbtv();
                    tell_room(VDP(chan)->room);
                    setbtv(roombb);
                    acqbtv(&room,spr("%8s",spr("%d",VDP(chan)->room)),0);
                    room.items[slot]=VDP(chan)->items[slot];
                    updbtv(&room);
                    for (n=0 ; nterms > n ; n++) {
                         if (in_room(n,VDP(chan)->room)) {
                              VDP(n)->items[slot]=VDP(chan)->items[slot];
                         }
                    }
                    rstbtv();
               }
          }
          else {
               prfmsg(NODROPA);
          }
          curusr(i);
          break;
     case 21:
          setbtv(roombb);
          if (acqbtv(&room,spr("%8s",spr("%ld",VDP(chan)->room)),0)) {
               place=0;
               while (room.mon[place] && place < 5) {
                    place++;
               }
               rstbtv();
               if (place < 5) {
                    setbtv(gamebb);
                    monster.maxhp=0;
                    acqbtv(&monster,spr("M%3sCLASS",spr("%d",CONJURED)),0);
                    if (acqbtv(&monster,spr("M%3s%5s",spr("%d",CONJURED),spr("%d",spell.power)),0)) {
                         slot=0;
                         count=0;
                         while (slot < 5) {
                              if (room.mon[slot]) {
                                   count++;
                              }
                              slot++;
                         }
                         if (monster.most > count) {
                              strcpy(room.monnam[place],monster.name);
                              strcpy(room.monspl[place],monster.spell);
                              room.monhp[place]=random_between(monster.minhp,(monster.maxhp+1));
                              room.monoff[place]=monster.offense;
                              room.mondef[place]=monster.defense;
                              room.mon[place]=spell.power;
                              room.moncls[place]=monster.class;
                              room.anger[place]=monster.anger;
                              room.mongld[place+1]=random_between((monster.gold/2),(monster.gold*2));
                              if (room.mongld[place+1] > MAXPILE) {
                                   room.mongld[place+1]=MAXPILE;
                              }
                              for (n=0 ; n < 10 ; n++) {
                                   if (random_between(1L,100L) <= (long)monster.chance[n] && monster.items[n]) {
                                        slot=0;
                                        while (room.monitm[place][slot] && slot < 10) {
                                             slot++;
                                        }
                                        if (slot < 10) {
                                             room.monitm[place][slot]=monster.items[n];
                                             for (i=0 ; nterms > i ; i++) {
                                                  if (in_room(i,VDP(i)->room)) {
                                                       VDP(i)->monitm[place][slot]=monster.items[n];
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
                              number=VDP(chan)->room;
                              strcpy(room.key,spr("%8s",spr("%ld",number)));
                              acqbtv(NULL,spr("%8s",spr("%ld",number)),0);
                              updbtv(&room);
                              prfmsg(NEWMON,room.monnam[place]);
                              tell_room(number);
                              for (slot=0 ; nterms > slot ; slot++) {
                                   if (in_room(slot,number)) {
                                        VDP(slot)->mon[place]=room.mon[place];
                                        strcpy(VDP(slot)->monnam[place],room.monnam[place]);
                                        strcpy(VDP(slot)->monspl[place],room.monspl[place]);
                                        VDP(slot)->monhp[place]=room.monhp[place];
                                        VDP(slot)->monoff[place]=room.monoff[place];
                                        VDP(slot)->mondef[place]=room.mondef[place];
                                        VDP(slot)->moncls[place]=room.moncls[place];
                                        VDP(slot)->anger[place]=room.anger[place];
                                   }
                              }
                         }
                    }
               }
          }
          break;
     case 22:
          break;
     case 23:
          break;
     }
}

/* Write the edited spell to storage. */
void save_spell(void)
{
     setbtv(gamebb);
     if (acqbtv(NULL,vdaptr,0)) {
          updbtv(vdaptr);
     }
     else {
          insbtv(vdaptr);
     }
     rstbtv();
}

/* Enumerate spell definitions. */
void list_spells(void)
{
     setbtv(gamebb);
     strcpy(spell.key,"2");
     while (agtbtv(&spell,spell.key,0) && spell.key[0] == '2') {
          prf("%s,",&spell.key[1]);
     }
     rstbtv();
}

/* Display the selected spell. */
void show_spell(void)
{
     prfmsg(SPLSUR2,&spell.key[1],spell.level,spell.energy,spell.items[0],((spell.consumed&1) ? "Disappears" : "Remains"),spell.items[1],((spell.consumed&2) ? "Disappears" : "Remains"),spell.items[2],((spell.consumed&4) ? "Disappears" : "Remains"),spell.items[3],((spell.consumed&8) ? "Disappears" : "Remains"),spell.items[4],((spell.consumed&16) ? "Disappears" : "Remains"),spell.items[5],((spell.consumed&32) ? "Disappears" : "Remains"),spell.items[6],((spell.consumed&64) ? "Disappears" : "Remains"),spell.items[7],((spell.consumed&128) ? "Disappears" : "Remains"));
     prfmsg(SPLSR3,(strlen(spell.success) > 0 ? spell.success : dfspsc),(strlen(spell.failure) > 0 ? spell.failure : dfspfl),splrng[spell.range-1],spltyp[spell.type-1],spell.power);
}

/* Take away what sex, race and class added.  The option numbers have the wrong sign. */
void remove_bonuses(int chan)
{
     if (VDP(chan)->sex == 'M') {
          VDP(chan)->str-=2;
          VDP(chan)->intel-=2;
     }
     else if (VDP(chan)->sex == 'F') {
          VDP(chan)->agi-=2;
          VDP(chan)->chr-=2;
     }
     else if (VDP(chan)->sex == 'O') {
          VDP(chan)->wis-=2;
          VDP(chan)->con-=2;
     }
     VDP(chan)->str-=numopt((VDP(chan)->race-1)*8-RACSTR1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSSTR1,-9,9);
     VDP(chan)->agi-=numopt((VDP(chan)->race-1)*8-RACAGI1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSAGI1,-9,9);
     VDP(chan)->intel-=numopt((VDP(chan)->race-1)*8-RACINT1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSINT1,-9,9);
     VDP(chan)->wis-=numopt((VDP(chan)->race-1)*8-RACWIS1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSWIS1,-9,9);
     VDP(chan)->chr-=numopt((VDP(chan)->race-1)*8-RACCHR1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSCHR1,-9,9);
     VDP(chan)->con-=numopt((VDP(chan)->race-1)*8-RACCON1,-9,9)-numopt((VDP(chan)->class-1)*6-CLSCON1,-9,9);
}

/* Apply temporary spell modifiers. */
void add_bonuses(int chan)
{
     if (VDP(chan)->sex == 'M') {
          VDP(chan)->str+=2;
          VDP(chan)->intel+=2;
     }
     else if (VDP(chan)->sex == 'F') {
          VDP(chan)->agi+=2;
          VDP(chan)->chr+=2;
     }
     else if (VDP(chan)->sex == 'O') {
          VDP(chan)->wis+=2;
          VDP(chan)->con+=2;
     }
     VDP(chan)->str+=numopt(RACSTR1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSSTR1+(VDP(chan)->class-1)*6,-9,9);
     VDP(chan)->agi+=numopt(RACAGI1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSAGI1+(VDP(chan)->class-1)*6,-9,9);
     VDP(chan)->intel+=numopt(RACINT1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSINT1+(VDP(chan)->class-1)*6,-9,9);
     VDP(chan)->wis+=numopt(RACWIS1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSWIS1+(VDP(chan)->class-1)*6,-9,9);
     VDP(chan)->chr+=numopt(RACCHR1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSCHR1+(VDP(chan)->class-1)*6,-9,9);
     VDP(chan)->con+=numopt(RACCON1+(VDP(chan)->race-1)*8,-9,9)+numopt(CLSCON1+(VDP(chan)->class-1)*6,-9,9);
}
