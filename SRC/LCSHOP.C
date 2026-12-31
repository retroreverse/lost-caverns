/* The bank and the shops. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Process a transaction at a bank or shop. */
void shopping(void)
{
     int place;  /* Place */
     long amount;  /* Quantity being transferred */
     unsigned slot;  /* Selected table position */

     switch (usrptr->substt) {
     case BANKSW:
          if (margc != 1) {
               prfmsg(BANKSW,goldxch,platxch);
          }
          else if (sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=CURGLD,spr("%ld",VDA->gold),spr("%d",goldxch),spr("%ld",VDA->gold/goldxch));
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=CURPLT,spr("%d",platxch),spr("%ld",VDA->platinum));
          }
          else if (sameas(margv[0],"x")) {
               enter_room();
               prfmsg(EXIBNK,VDA->name);
               tell_others(VDA->room);
          }
          else {
               prfmsg(BANKSW,goldxch,platxch);
          }
          break;
     case CURGLD:
          if (margc != 1) {
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          else if ((amount=atol(margv[0])) < 0 || VDA->gold/goldxch < amount) {
               prfmsg(INVAMT);
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          else {
               VDA->gold-=amount*goldxch;
               VDA->platinum+=amount;
               prfmsg(BUYPLT,spr("%ld",amount));
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          break;
     case CURPLT:
          if (margc != 1) {
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          else if ((amount=atol(margv[0])) < 0 || VDA->platinum < amount || amount*platxch+VDA->gold > 9999999L) {
               prfmsg(INVAMT);
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          else {
               VDA->gold+=amount*platxch;
               VDA->platinum-=amount;
               prfmsg(SELPLT,spr("%ld",amount));
               prfmsg(usrptr->substt=BANKSW,goldxch,platxch);
          }
          break;
     case ENTSHP:
          if (margc == 1 && (slot=atol(margv[0])) > 0 && slot < 11) {
               if (!VDA->shpitem[slot-1]) {
                    prfmsg(INVITM);
                    show_shop();
               }
               else {
                    VDA->slot=slot-1;
                    prfmsg(usrptr->substt=BUYSEL);
               }
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               enter_room();
               prfmsg(EXISHP,VDA->name);
               tell_others(VDA->room);
          }
          else if (margc == 1 && (sameas(margv[0],"?") || sameas(margv[0],"help"))) {
               prfmsg(SHPHLP);
          }
          else {
               prfmsg(INVITM);
               show_shop();
          }
          break;
     case BUYSEL:
          if (margc == 1 && sameas(margv[0],"B")) {
               slot=VDA->slot;
               /* looks at the second item, whatever was chosen */
               if (VDA->shpbuy[1]) {
                    prfmsg(usrptr->substt=OFFERB,VDA->shpbuy[slot]);
               }
               else {
                    prfmsg(NOT4BUY);
                    show_shop();
                    usrptr->substt=ENTSHP;
               }
          }
          else if (margc == 1 && sameas(margv[0],"S")) {
               slot=VDA->slot;
               if (VDA->shpsell[1]) {
                    prfmsg(usrptr->substt=OFFERS,VDA->shpsell[slot]);
               }
               else {
                    prfmsg(NOT4SELL);
                    show_shop();
                    usrptr->substt=ENTSHP;
               }
          }
          else if (margc == 1 && sameas(margv[0],"X")) {
               enter_room();
               prfmsg(EXISHP,VDA->name);
               tell_others(VDA->room);
          }
          else {
               prfmsg(BUYSEL);
          }
          break;
     case OFFERB:
          if (margc == 1 && sameas(margv[0],"y")) {
               place=0;
               for (slot=0 ; slot < 20 ; slot++) {
                    if (!VDA->sack[slot]) {
                         place++;
                    }
               }
               if (!place) {
                    prfmsg(TOOMAN);
                    enter_room();
                    prfmsg(EXISHP,VDA->name);
                    tell_others(VDA->room);
               }
               slot=weight_carried();
               if ((VDA->str*2) < slot) {
                    prfmsg(TOOBIG);
                    enter_room();
                    prfmsg(EXISHP,VDA->name);
                    tell_others(VDA->room);
               }
               /* slot is the weight carried by now, not the item */
               else if (VDA->shpbuy[slot] <= VDA->gold) {
                    place=0;
                    while (VDA->sack[place] && place < 20) {
                         place++;
                    }
                    if (place >= 20) {
                         prfmsg(NOTAKE);
                         prfmsg(usrptr->substt=GAMPRM);
                         show_prompt(usrnum);
                         prfmsg(EXISHP,VDA->name);
                         tell_others(VDA->room);
                    }
                    else {
                         VDA->gold-=VDA->shpbuy[slot];
                         VDA->sack[place]=VDA->shpitem[VDA->slot];
                         prfmsg(BUYACK);
                         save_player();
                         show_shop();
                         usrptr->substt=ENTSHP;
                         VDA->lastroom=VDA->room;
                    }
               }
               else {
                    prfmsg(BUYNOTA);
               }
          }
          else {
               enter_room();
               prfmsg(EXISHP,VDA->name);
               tell_others(VDA->room);
          }
          break;
     case OFFERS:
          if (margc == 1 && sameas(margv[0],"Y")) {
               place=0;
               while (VDA->shpitem[VDA->slot] != VDA->sack[place] && place < 20) {
                    place++;
               }
               if (place >= 20) {
                    prfmsg(NOSELL);
               }
               else {
                    VDA->gold+=VDA->shpsell[VDA->slot];
                    VDA->sack[place]=0;
                    prfmsg(THNKSL);
               }
               save_player();
               show_shop();
               usrptr->substt=ENTSHP;
               VDA->lastroom=VDA->room;
          }
          else {
               enter_room();
               prfmsg(EXISHP,VDA->name);
               tell_others(VDA->room);
          }
          break;
     }
     output(usrnum);
}

/* Fetch the shop record. */
int load_shop(void)
{
     char i;

     setbtv(gamebb);
     setmbk(gamemb);
     if (acqbtv(&shop,spr("S%5s",spr("%d",VDA->shop)),0)) {
          for (i=0 ; i < 10 ; i++) {
               VDA->shpitem[i]=shop.items[i];
               VDA->shpqty[i]=shop.qty[i];
               VDA->shpbuy[i]=shop.buy[i];
               VDA->shpsell[i]=shop.sell[i];
          }
          strcpy(VDA->shpname,shop.name);
          VDA->shpunused1=shop.unused1;
          VDA->shpunused2=shop.unused2;
          return(1);
     }
     else {
          return(0);
     }
}

/* Display the shop's offerings. */
void show_shop(void)
{
     int i;

     prfmsg(SHOPSW,VDA->shpname);
     for (i=0 ; i < 10 ; i++) {
          if (VDA->shpitem[i] > 0) {
               setbtv(gamebb);
               acqbtv(&item,spr("I%5s",spr("%d",VDA->shpitem[i])),0);
               if (!VDA->shpbuy[i] && VDA->shpsell[i]) {
                    prfmsg(SHOPLN,i+1,item.name,"X",spr("%d",VDA->shpsell[i]));
               }
               else if (VDA->shpbuy[i] && !VDA->shpsell[i]) {
                    prfmsg(SHOPLN,i+1,item.name,spr("%d",VDA->shpbuy[i]),"X");
               }
               else if (!VDA->shpbuy[i] && !VDA->shpsell[i]) {
                    prfmsg(SHOPLN,i+1,item.name,"X","X");
               }
               else {
                    prfmsg(SHOPLN,i+1,item.name,spr("%d",VDA->shpbuy[i]),spr("%d",VDA->shpsell[i]));
               }
               rstbtv();
          }
     }
     prfmsg(SHOPCM);
}
