/* Items: the commands that handle them and the item editor. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Save the editor's item record, inserting it if the key is new. */
void save_item(void)
{
     setbtv(gamebb);
     setmem(&item,sizeof(item),0);
     item.number=VDA->room;
     strcpy(item.key,spr("I%5s",spr("%d",item.number)));
     item.breaks=VDA->hp;
     item.body=VDA->agi;
     item.offense=VDA->race;
     item.defense=VDA->class;
     item.weight=VDA->weight;
     item.energy=VDA->str;
     item.level=VDA->height;
     strcpy(item.spell,VDA->monspl[0]);
     item.flags=VDA->food;
     strcpy(item.desc,VDA->desc);
     strcpy(item.name,VDA->creator);
     if (acqbtv(NULL,item.key,0)) {
          updbtv(&item);
     }
     else {
          insbtv(&item);
     }
}

/* Show the contents of the player's sack. */
void show_sack(void)
{
     int i;

     setbtv(gamebb);
     for (i=0 ; i < 20 ; i++) {
          if (acqbtv(&item,spr("I%5s",spr("%d",VDA->sack[i])),0)) {
               prfmsg(SACKTXT);
               break;
          }
          if (i == 19) {
               prfmsg(SACKTXT2);
          }
     }
     rstbtv();
}

/* Lists one item each time it is polled. */
void list_items(void)
{
     setbtv(gamebb);
     setmbk(gamemb);
     if (agtbtv(&item,session->topic,0) && item.key[0] == 'I') {
          prfmsg(LSITLN,item.number,item.name,item.offense,item.defense,item.weight,item.level,item.energy,kinds[item.body]);
          output(usrnum);
          strcpy(session->topic,item.key);
     }
     else {
          stop_polling(usrnum);
     }
     rstmbk();
     rstbtv();
}

/* Drop, use, give, get, cook, ready and the inventory commands. */
int item_command(void)
{
     int slot;  /* Selected table position */
     int place;  /* Place */
     unsigned amount;  /* Quantity being transferred */
     int chan;  /* Selected BBS channel */
     int other;  /* Other participant */

     setbtv(gamebb);
     if (sameas(margv[0],dropcmd)) {
          if (margc == 4 && sameas(margv[2],"locker")) {
               put_item(atol(margv[1]),atol(margv[3]));
          }
          else if (margc == 5 && sameas(margv[3],"locker")) {
               if (sameas(margv[2],"gold")) {
                    put_gold(atol(margv[1]),atol(margv[4]));
               }
               else if (sameas(margv[2],"food")) {
                    put_food(atol(margv[1]),atol(margv[4]));
               }
          }
          else if (margc == 3 && sameas(margv[2],"gold")) {
               if ((int)atol(margv[1]) > VDA->gold) {
                    prfmsg(DROP2MM);
               }
               else if ((int)atol(margv[1]) > MAXPILE) {
                    prfmsg(DROP2MG);
               }
               else {
                    VDA->gold-=(int)atol(margv[1]);
                    prfmsg(DRPGOLD,margv[1]);
                    VDA->rmgold+=(int)atol(margv[1]);
                    setbtv(roombb);
                    acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                    room.gold=VDA->rmgold;
                    updbtv(&room);
               }
          }
          else if (margc == 3 && sameas(margv[2],"food")) {
               if ((int)atol(margv[1]) > VDA->food) {
                    prfmsg(DROP2MM);
               }
               else {
                    VDA->food-=(int)atol(margv[1]);
                    prfmsg(DRPFOOD,margv[1]);
                    VDA->rmfood+=(int)atol(margv[1]);
                    setbtv(roombb);
                    acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                    room.food=VDA->rmfood;
                    updbtv(&room);
               }
          }
          else if (margc != 2 || (slot=(int)atol(margv[1])-1) < 0 || slot > 21 || !VDA->sack[slot]) {
               prfmsg(DROPHW);
          }
          else {
               place=0;
               while (VDA->items[place] && place < 10) {
                    place++;
               }
               if (place < 10) {
                    setbtv(roombb);
                    if (VDA->breaks[slot] >= random_between(1L,1001L)) {
                         prfmsg(BRKNIT,wornon[slot]);
                         VDA->off[slot]=0;
                         VDA->def[slot]=0;
                         (VDA->body-1)[slot]=0;
                         save_player();
                    }
                    VDA->items[place]=VDA->sack[slot];
                    VDA->sack[slot]=0;
                    acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                    room.items[place]=VDA->items[place];
                    updbtv(&room);
                    for (chan=0 ; nterms > chan ; chan++) {
                         if (in_room(chan,VDA->room)) {
                              VDP(chan)->items[place]=VDA->items[place];
                         }
                    }
                    rstbtv();
                    setbtv(gamebb);
                    acqbtv(&item,spr("I%5s",spr("%d",VDA->items[place])),0);
                    rstbtv();
                    prfmsg(ITDROP,VDA->name,item.name);
                    tell_others(VDA->room);
                    prfmsg(DROPPED,item.name);
               }
               else {
                    prfmsg(NODROP);
               }
          }
     }
     else if (sameas(margv[0],usecmd)) {
          setbtv(gamebb);
          /* always true */
          if ((slot=atol(margv[1])) < 11 || slot >= 1) {
               if (acqbtv(&item,spr("I%5s",spr("%d",(VDA->body-1)[slot])),0) && acqbtv(&spell,spr("2%s",strupr(item.spell)),0)) {
                    cast_spell();
               }
          }
          else {
               prfmsg(USEHELP);
          }
          rstbtv();
     }
     else if (sameas(margv[0],givecmd)) {
          if (margc > 3 && sameas(margv[2],"gold")) {
               if (!VDA->gold) {
                    prfmsg(NOGOLD2G);
               }
               else if ((amount=atol(margv[1])) > VDA->gold) {
                    prfmsg(NOGOLD2M);
               }
               else if (find_player_word(&other,3) == 1) {
                    VDA->gold-=amount;
                    VDP(other)->gold+=amount;
                    prfmsg(GOLDGAVE,VDA->name,amount);
                    show_prompt(usrnum);
                    output_awake(other);
                    prfmsg(GOLDGIVE,VDP(other)->name,amount);
               }
               else if (find_player(&other) > 1) {
                    prfmsg(SPECIF);
               }
               else if (!find_player(&other)) {
                    prfmsg(NOMOVE);
               }
               else {
                    prfmsg(HELPGIVE);
               }
          }
          else if (margc > 3 && sameas(margv[2],"food")) {
               if (!VDA->food) {
                    prfmsg(NOFOOD2G);
               }
               else if ((amount=atol(margv[1])) > VDA->food) {
                    prfmsg(NOFOOD2M);
               }
               else if (find_player_word(&other,3) == 1) {
                    VDA->food-=amount;
                    VDP(other)->food+=amount;
                    prfmsg(FOODGAVE,VDA->name,amount);
                    show_prompt(usrnum);
                    output_awake(other);
                    prfmsg(FOODGIVE,VDP(other)->name,amount);
               }
               else if (find_player(&other) > 1) {
                    prfmsg(SPECIF);
               }
               else if (!find_player(&other)) {
                    prfmsg(NOMOVE);
               }
               else {
                    prfmsg(HELPGIVE);
               }
          }
          else if (margc != 3 || (slot=atol(margv[1])) < 1 || slot > 20) {
               prfmsg(HELPGIVE);
          }
          else {
               if (!VDA->sack[slot-1]) {
                    prfmsg(NOLUCK);
               }
               else if (find_player_word(&other,2) == 1) {
                    place=0;
                    while (VDP(other)->sack[place] && place < 20) {
                         place++;
                    }
                    if (place < 20) {
                         VDP(other)->sack[place]=VDA->sack[slot-1];
                         VDA->sack[slot-1]=0;
                         prfmsg(ITEMGAVE,VDA->name);
                         show_prompt(usrnum);
                         output_awake(other);
                         prfmsg(ITEMGIVE,VDP(other)->name);
                    }
                    else {
                         prfmsg(THEYFULL);
                    }
               }
               else if (find_player(&other) > 1) {
                    prfmsg(SPECIF);
               }
               else if (!find_player(&other)) {
                    prfmsg(NOMOVE);
               }
               else {
                    prfmsg(HELPGIVE);
               }
          }
     }
     else if (sameas(margv[0],get2cmd) || sameas(margv[0],getcmd)) {
          if (margc == 4 && sameas(margv[2],"locker")) {
               get_item(atol(margv[1]),atol(margv[3]));
          }
          else if (margc == 5 && sameas(margv[3],"locker")) {
               if (sameas(margv[2],"gold")) {
                    get_gold(atol(margv[1]),atol(margv[4]));
               }
               else if (sameas(margv[2],"food")) {
                    get_food(atol(margv[1]),atol(margv[4]));
               }
          }
          else if (margc == 2 && sameas(margv[1],"gold")) {
               if (!VDA->rmgold) {
                    prfmsg(NOGOLD4U);
               }
               else {
                    VDA->gold+=VDA->rmgold;
                    prfmsg(GETGOLD,VDA->rmgold);
                    VDA->rmgold=0;
                    setbtv(roombb);
                    acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                    room.gold=0;
                    updbtv(&room);
               }
          }
          else if (margc == 2 && sameas(margv[1],"food")) {
               if (!VDA->rmfood) {
                    prfmsg(NOFOOD4U);
               }
               else {
                    VDA->food+=VDA->rmfood;
                    prfmsg(GETFOOD,VDA->rmfood);
                    VDA->rmfood=0;
                    setbtv(roombb);
                    acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                    room.food=0;
                    updbtv(&room);
               }
          }
          else if (margc >= 2 && (slot=(int)atol(margv[1])-1) > -1 && slot < 10 && VDA->items[slot]) {
               place=0;
               while (VDA->sack[place] && place < 20) {
                    place++;
               }
               if (place < 20) {
                    if ((VDA->str*2) > weight_carried()) {
                         prfmsg(TBTOTAKE);
                    }
                    setbtv(gamebb);
                    if (acqbtv(&item,spr("I%5s",spr("%d",VDA->items[slot])),0)) {
                         setbtv(roombb);
                         VDA->sack[place]=VDA->items[slot];
                         VDA->items[slot]=0;
                         acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                         room.items[slot]=0;
                         updbtv(&room);
                         for (chan=0 ; nterms > chan ; chan++) {
                              if (in_room(chan,VDA->room)) {
                                   VDP(chan)->items[slot]=0;
                              }
                         }
                         rstbtv();
                    }
                    else {
                         setbtv(roombb);
                         prfmsg(ITVANI,slot+1);
                         tell_here();
                         acqbtv(&room,spr("%8s",spr("%d",VDA->room)),0);
                         room.items[slot]=0;
                         updbtv(&room);
                         for (chan=0 ; nterms > chan ; chan++) {
                              if (in_room(chan,VDA->room)) {
                                   VDP(chan)->items[slot]=0;
                              }
                         }
                    }
                    rstbtv();
                    if (VDA->sack[place] > 0) {
                         acqbtv(&item,spr("I%5s",spr("%d",VDA->items[slot])),0);
                         rstbtv();
                         prfmsg(ITTOOK,VDA->name,item.name);
                         tell_others(VDA->room);
                         prfmsg(ITAKEN,item.name);
                    }
                    else {
                         prfmsg(OOPSTK,VDA->name);
                         tell_others(VDA->room);
                         prfmsg(TAKEWH);
                    }
               }
               else {
                    prfmsg(NOTAKE);
               }
          }
          else {
               prfmsg(TAKEHW);
          }
     }
     else if (sameas(margv[0],cookcmd)) {
          setbtv(gamebb);
          if (VDA->food > 10000) {
               prfmsg(NOCOOK,VDA->food);
          }
          else if (margc == 2 && (slot=atol(margv[1])) >= 1 && slot <= 20 && acqbtv(&item,spr("I%5s",spr("%d",VDA->sack[slot-1])),0) && (item.flags&IT_FOOD)) {
               VDA->sack[slot-1]=0;
               if (random_between(1L,50L) > random_between(1L,VDA->intel)) {
                    prfmsg(FDBURN,item.weight*5);
                    VDA->food+=item.weight*5;
               }
               else {
                    prfmsg(FDCOOK,item.weight*50);
                    VDA->food+=item.weight*50;
               }
               for (place=0 ; place < 4 ; place++) {
                    for (slot=0 ; slot < 6 ; slot++) {
                         if (VDA->exits[slot]) {
                              wander(VDA->exits[slot]);
                         }
                    }
                    for (slot=0 ; slot < 4 ; slot++) {
                         if (VDA->diags[slot]) {
                              wander(VDA->diags[slot]);
                         }
                    }
               }
               save_player();
          }
          else {
               prfmsg(HOWCOOK);
          }
          rstbtv();
     }
     else if (sameas(margv[0],reacmd) || sameas(margv[0],rea2cmd)) {
          setbtv(gamebb);
          if (margc != 3 || (slot=atol(margv[1])) < 1 || slot > 10 || (place=atol(margv[2])) < 1 || place > 20) {
               prfmsg(HOWRDY);
          }
          else {
               if (!VDA->sack[place-1]) {
                    VDA->off[slot-1]=0;
                    VDA->def[slot-1]=0;
                    amount=(VDA->body-1)[slot];
                    (VDA->body-1)[slot]=VDA->sack[place-1];
                    VDA->sack[place-1]=amount;
                    if (read_item(amount)) {
                         prfmsg(UNREDY);
                    }
                    else {
                         prfmsg(NOITEM);
                    }
                    save_player();
               }
               else if (read_item(VDA->sack[place-1]) && samein(kinds[item.body],bodypart[slot-1]) && !read_item(VDA->body[3]) && !(read_item(VDA->body[2]) && slot == 10) && !(read_item(VDA->body[9]) && (slot == 3 || slot == 4)) && VDA->level >= item.level) {
                    VDA->off[slot-1]=item.offense;
                    VDA->def[slot-1]=item.defense;
                    VDA->breaks[slot-1]=item.breaks;
                    VDA->eng[slot-1]=item.energy;
                    prfmsg(READYD);
                    amount=(VDA->body-1)[slot];
                    (VDA->body-1)[slot]=VDA->sack[place-1];
                    VDA->sack[place-1]=amount;
                    save_player();
               }
               else if (VDA->level < item.level) {
                    prfmsg(HGRLVL);
               }
               else if (((read_item(VDA->body[3]) || read_item(VDA->body[2])) && slot == 10) || (read_item(VDA->body[9]) && (slot == 3 || slot == 4))) {
                    prfmsg(HANDSNO);
               }
               else {
                    prfmsg(WORNNO);
               }
          }
     }
     else if (margc == 1 && sameas(margv[0],invcmd)) {
          prfmsg(EQTXT);
          show_sack();
     }
     else if (sameas(margv[0],sackcmd)) {
          show_sack();
     }
     else if (sameas(margv[0],eqcmd)) {
          prfmsg(EQTXT);
     }
     else if (sameas(margv[0],goldcmd)) {
          prfmsg(GOLDTXT);
     }
     else {
          return(0);
     }
     update_armor();
     return(1);
}

/* Read an item into `item`. */
int read_item(int number)
{
     setbtv(gamebb);
     if (acqbtv(&item,spr("I%5s",spr("%d",number)),0)) {
          rstbtv();
          return(1);
     }
     else {
          rstbtv();
          return(0);
     }
}

/* Is it in the player's sack?  Number 0 stands for no item needed. */
int has_item(int number)
{
     int i;

     if (!number) {
          return(1);
     }
     else {
          for (i=0 ; i < 20 ; i++) {
               if (VDA->sack[i] == number) {
                    return(1);
               }
          }
          return(0);
     }
}

/* The item editor. */
void edit_items(void)
{
     unsigned value;  /* Numeric value being processed */
     int signedval;  /* Signedval */

     switch (usrptr->substt) {
     case ITMMNU:
          ITMV->flags&=~P_EDITING;
          if (margc != 1) {
               prfmsg(ITMMNU);
          }
          else if (sameas(margv[0],"1")) {
               prfmsg(ITMLST);
               strcpy(session->topic,"I");
               begin_polling(usrnum,list_items);
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=WHTITM);
          }
          else if (sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=ITMEDT);
          }
          else if (sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=DELITM);
          }
          else if (sameas(margv[0],"x")) {
               show_main_menu();
          }
          else {
               prfmsg(ITMMNU);
          }
          break;
     case WHTITM:
          if (margc >= 1 && inplen < 30 && inplen > 2) {
               rstrin();
               strcpy(ITMV->name,margv[0]);
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    setmem(ITMV->desc,400,0);
                    prfmsg(usrptr->substt=ITMOFF);
                    btumil(usrnum,3);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
               }
          }
          else {
               prfmsg(WHTITM);
          }
          break;
     case ITMOFF:
          if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else if (margc == 1 && (signedval=atol(margv[0])) >= 0 && signedval < 256) {
               ITMV->offense=signedval;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMDEF);
               }
          }
          else {
               prfmsg(ITMOFF);
          }
          break;
     case ITMDEF:
          if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else if (margc == 1 && (signedval=atol(margv[0])) >= 0 && signedval < 256) {
               ITMV->defense=signedval;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMWGT);
                    btumil(usrnum,2);
               }
          }
          else {
               prfmsg(ITMDEF);
          }
          break;
     case ITMWGT:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 100) {
               ITMV->weight=value;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMLVL);
                    btumil(usrnum,3);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else {
               prfmsg(ITMWGT);
          }
          break;
     case ITMLVL:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               ITMV->level=value;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMENG);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else {
               prfmsg(ITMLVL);
          }
          break;
     case ITMENG:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 256) {
               ITMV->energy=value;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMBOD);
                    btumil(usrnum,1);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else {
               prfmsg(ITMENG);
          }
          break;
     case ITMBOD:
          if (margc == 1 && (value=atol(margv[0])) > 0 && value < 10) {
               ITMV->body=value-1;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else if (value == 1) {
                    btumil(usrnum,1);
                    prfmsg(usrptr->substt=ITMEAT);
               }
               else {
                    btumil(usrnum,4);
                    prfmsg(usrptr->substt=ITMBRK);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else {
               prfmsg(ITMBOD);
          }
          break;
     case ITMEAT:
          if (margc == 1 && sameas(margv[0],"y")) {
               ITMV->uses|=IT_FOOD;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMOV);
               }
          }
          else {
               ITMV->uses&=~IT_FOOD;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMOV);
               }
          }
          break;
     case ITMMOV:
          if (margc == 1 && sameas(margv[0],"y")) {
               ITMV->uses|=IT_MOVABLE;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMUSE);
               }
          }
          else {
               ITMV->uses&=~IT_MOVABLE;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMUSE);
               }
          }
          break;
     case ITMUSE:
          if (margc == 1 && sameas(margv[0],"y")) {
               ITMV->uses|=IT_USABLE;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMABI);
                    btumil(usrnum,255);
               }
          }
          else {
               ITMV->uses&=~IT_USABLE;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMABI);
               }
               btumil(usrnum,255);
          }
          break;
     case ITMABI:
          if (margc == 1 && inplen < 20 && inplen > 2) {
               strcpy(ITMV->spell,strupr(margv[0]));
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMBRK);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
               }
          }
          else if (!margc) {
               strcpy(ITMV->spell," ");
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMBRK);
               }
          }
          else {
               prfmsg(ITMABI);
          }
          break;
     case ITMBRK:
          if (margc == 1 && (value=atol(margv[0])) < 1001) {
               ITMV->breaks=value;
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMSUR,ITMV->name,ITMV->offense,ITMV->defense,ITMV->weight,ITMV->level,ITMV->energy,kinds[ITMV->body],ITMV->breaks);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (ITMV->flags&P_EDITING) {
                    show_item_menu();
               }
               else {
                    prfmsg(usrptr->substt=ITMMNU);
                    btumil(usrnum,255);
               }
          }
          else {
               prfmsg(ITMBRK);
          }
          break;
     case ITMSUR:
          if (margc == 1 && sameas(margv[0],"y")) {
               highitem++;
               ITMV->number=(long)highitem;
               save_item();
               btumil(usrnum,255);
               prfmsg(usrptr->substt=ITMMNU);
          }
          else if (margc == 1 && sameas(margv[0],"n")) {
               prfmsg(usrptr->substt=ITMMNU);
          }
          else {
               prfmsg(ITMSUR,ITMV->name,ITMV->offense,ITMV->defense,ITMV->weight,ITMV->level,ITMV->energy,kinds[ITMV->body],VDA->con);   /* not the chance to break */
          }
          break;
     case DELITM:
          setbtv(gamebb);
          if (margc == 1 && (value=atol(margv[0])) > 0 && acqbtv(&item,spr("I%5s",spr("%d",value)),0)) {
               prfmsg(usrptr->substt=ITMDSR,item.name,item.offense,item.defense,item.weight,item.level,item.energy,kinds[item.body]);
               ITMV->number=(long)item.number;
          }
          else if (sameas(margv[0],"x")) {
               show_main_menu();
          }
          break;
     case ITMDSR:
          setbtv(gamebb);
          if (margc == 1 && sameas(margv[0],"y") && acqbtv(NULL,spr("I%5s",spr("%d",ITMV->number)),0)) {
               delbtv();
          }
          show_main_menu();
          break;
     case ITMEDT:
          ITMV->flags|=P_EDITING;
          setbtv(gamebb);
          if (margc == 1 && acqbtv(&item,spr("I%5s",spr("%d",(int)atol(margv[0]))),0)) {
               strcpy(ITMV->name,item.name);
               ITMV->number=(int)atol(margv[0]);
               ITMV->offense=item.offense;
               ITMV->defense=item.defense;
               ITMV->weight=item.weight;
               ITMV->level=item.level;
               ITMV->energy=item.energy;
               ITMV->body=item.body;
               ITMV->breaks=item.breaks;
               ITMV->uses=item.flags;
               strcpy(ITMV->spell,item.spell);
               strcpy(ITMV->desc,item.desc);
               show_item_menu();
          }
          else {
               prfmsg(NSITEM);
               prfmsg(usrptr->substt=ITMMNU);
          }
          break;
     case IEDWHT:
          if (margc == 1 && sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=WHTITM);
          }
          else if (margc == 1 && sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=ITMOFF);
          }
          else if (margc == 1 && sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=ITMDEF);
          }
          else if (margc == 1 && sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=ITMWGT);
          }
          else if (margc == 1 && sameas(margv[0],"5")) {
               prfmsg(usrptr->substt=ITMLVL);
          }
          else if (margc == 1 && sameas(margv[0],"6")) {
               prfmsg(usrptr->substt=ITMENG);
          }
          else if (margc == 1 && sameas(margv[0],"7")) {
               prfmsg(usrptr->substt=ITMBOD);
          }
          else if (margc == 1 && sameas(margv[0],"8")) {
               bgnedt(400,ITMV->desc,NULL,0,item_edited,0);
               show_item_menu();
          }
          else if (margc == 1 && sameas(margv[0],"9")) {
               prfmsg(usrptr->substt=ITMBRK);
          }
          else if (margc == 1 && sameas(margv[0],"A")) {
               prfmsg(usrptr->substt=ITMEAT);
          }
          else if (margc == 1 && sameas(margv[0],"B")) {
               prfmsg(usrptr->substt=ITMMOV);
          }
          else if (margc == 1 && sameas(margv[0],"C")) {
               prfmsg(usrptr->substt=ITMUSE);
          }
          else if (margc == 1 && sameas(margv[0],"D")) {
               prfmsg(usrptr->substt=ITMABI);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               save_item();
               prfmsg(usrptr->substt=ITMMNU);
          }
          else if (margc == 1 && sameas(margv[0],"q")) {
               prfmsg(usrptr->substt=ITMMNU);
          }
          else {
               show_item_menu();
          }
          break;
     }
     output(usrnum);
}

/* Total the weight of the player's inventory. */
int weight_carried(void)
{
     int i;
     int weight;  /* Weight used for encumbrance */

     weight=0;
     for (i=0 ; i < 20 ; i++) {
          if (VDA->sack[i]) {
               acqbtv(&item,spr("I%5s",spr("%d",VDA->sack[i])),0);
               weight+=item.weight;
          }
     }
     for (i=0 ; i < 10 ; i++) {
          if (worn_item(i)) {
               acqbtv(&item,spr("I%5s",spr("%d",worn_item(i))),0);
               VDA->wgt[i]=item.weight;
               weight+=VDA->wgt[i];
          }
     }
     weight+=(int)VDA->food/100;
     weight+=(int)VDA->gold/250;
     return(weight);
}

/* Find the item worn in a body slot. */
int worn_item(int part)
{
     return(VDA->body[part]);
}

/* Find the equipment in another character's body slot. */
int worn_item_of(int part,int chan)
{
     return(VDP(chan)->body[part]);
}
