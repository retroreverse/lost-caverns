/* Lockers. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Dispatch the player's locker command. */
int locker_command(void)
{
     int i;

     if (margc == 1 && sameas(margv[0],hlkcmd)) {
          prfmsg(LOKRHELP,blkcmd,0,olkcmd,llkcmd,getcmd,dropcmd);
          if (hasmkey(GAMEOP)) {
               prfmsg(LKOPHELP,lkrtcmd);
          }
     }
     else if (margc == 1 && sameas(margv[0],blkcmd)) {
          prfmsg(usrptr->substt=BUYINGLK,locksize[1],l2as(lockgold[1]),l2as(lockfood[1]),locksize[2],l2as(lockgold[2]),l2as(lockfood[2]),locksize[3],l2as(lockgold[3]),l2as(lockfood[3]));
     }
     else if (margc == 2 && sameas(margv[0],"lockstat") && hasmkey(GAMEOP)) {
          setbtv(gamebb);
          if (acqbtv(&locker,spr("L%5s",spr("%d",(int)atol(margv[1]))),0)) {
               prf("Locker Status: Combo %d %d %d",locker.combo1,locker.combo2,locker.combo3);
          }
          else {
               prf("Locker is invalid");
          }
          rstbtv();
     }
     else if (sameas(margv[0],"dellock") && hasmkey(GAMEOP)) {
          setbtv(gamebb);
          for (i=1 ; i < highlock ; i++) {
               strcpy(locker.key,spr("L%5s",spr("%d",i)));
               if (acqbtv(&locker,locker.key,0)) {
                    delbtv();
               }
          }
          rstbtv();
          highlock=1;
     }
     else if (sameas(margv[0],llkcmd)) {
          if (margc == 2) {
               /* there is no third word */
               strcpy(locker.key,spr("L%5s",spr("%d",(int)atol(margv[2]))));
               if (acqbtv(&locker,locker.key,0)) {
                    locker.locked=0;
                    updbtv(&locker);
                    prfmsg(LOKRLOKD);
               }
               else {
                    prfmsg(BADLOKR);
               }
          }
          else {
               prfmsg(LOCKHELP);
          }
     }
     else if (sameas(margv[0],olkcmd)) {
          if (margc == 2) {
               setbtv(gamebb);
               strcpy(locker.key,spr("L%5s",spr("%d",(int)atol(margv[1]))));
               if (acqbtv(&locker,locker.key,0) && margv[1] > 0) {
                    echsec(2,10);
                    prfmsg(usrptr->substt=OPENLOKR);
               }
               else {
                    prfmsg(BADLOKR);
               }
               rstbtv();
          }
          else {
               prfmsg(OPENHELP,olkcmd);
          }
     }
     else if (sameas(margv[0],"cleanup")) {
          collect_rent();
     }
     else if (sameas(margv[0],"ll")) {
          if (margc == 2) {
               setbtv(gamebb);
               strcpy(locker.key,spr("L%5s",spr("%d",(int)atol(margv[1]))));
               prfmsg(LLISTH);
               if (acqbtv(&locker,locker.key,0)) {
                    for (i=0 ; locker.size > i ; i++) {
                         prfmsg(LLISTI,i,worn_text(locker.items[i]));
                    }
                    prfmsg(LLISTF,locker.gold);
                    prfmsg(LLISTG,locker.food);
               }
               else {
                    prfmsg(BADLOKR);
               }
               rstbtv();
          }
          else {
               prfmsg(LLHELP);
          }
     }
     else {
          return(0);
     }
     return(1);
}

/* Process a reply to the locker prompt. */
void locker_input(void)
{
     switch (usrptr->substt) {
     case OPENLOKR:
          setbtv(gamebb);
          acqbtv(&locker,locker.key,0);
          if ((int)atol(margv[0]) == locker.combo1 && (int)atol(margv[1]) == locker.combo2 && (int)atol(margv[2]) == locker.combo3) {
               locker.locked=0;
               updbtv(&locker);
               prf("Your locker is unlocked");
          }
          else {
               prfmsg(BADLOKR);
          }
          show_prompt(usrnum);
          usrptr->substt=GAMPRM;
          output(usrnum);
          rstbtv();
          echon();
          break;
     case BUYINGLK:
          if (margc == 1 && sameas(margv[0],"x")) {
               usrptr->substt=GAMPRM;
               show_prompt(usrnum);
               output(usrnum);
          }
          else if (margc == 1 && (int)atol(margv[0]) == 1) {
               buy_locker(1);
               usrptr->substt=GAMPRM;
               show_prompt(usrnum);
               output(usrnum);
          }
          else if (margc == 1 && (int)atol(margv[0]) == 2) {
               buy_locker(2);
               usrptr->substt=GAMPRM;
               show_prompt(usrnum);
               output(usrnum);
          }
          else if (margc == 1 && (int)atol(margv[0]) == 3) {
               buy_locker(3);
               usrptr->substt=GAMPRM;
               show_prompt(usrnum);
               output(usrnum);
          }
          break;
     }
}

/* Move an item from the sack into storage. */
void put_item(int slot,int number)
{
     if (VDA->sack[slot-1]) {
          strcpy(locker.key,spr("L%5s",spr("%d",number)));
          if (acqbtv(&locker,locker.key,0)) {
               if (!locker.locked) {
                    locker.items[free_locker_slot()]=VDA->sack[slot-1];
                    VDA->sack[slot-1]=0;
                    updbtv(&locker);
                    update_armor();
               }
               else {
                    prfmsg(SORYLOKD);
               }
          }
          else {
               prfmsg(BADLOKR);
          }
     }
}

/* Transfer a stored item to the player's sack. */
void get_item(int slot,int number)
{
     setbtv(gamebb);
     strcpy(locker.key,spr("L%5s",spr("%d",number)));
     if (acqbtv(&locker,locker.key,0)) {
          if (locker.items[slot]) {
               VDA->sack[free_sack_slot()]=locker.items[slot];
               locker.items[slot]=0;
               updbtv(&locker);
               update_armor();
          }
          else {
               prf("empty slot");
          }
     }
     else {
          prfmsg(BADLOKR);
     }
     rstbtv();
}

/* Withdraw gold from the locker. */
void get_gold(int amount,int number)
{
     setbtv(gamebb);
     strcpy(locker.key,spr("L%5s",spr("%d",number)));
     if (acqbtv(&locker,locker.key,0)) {
          if (!locker.locked) {
               if (amount > 0 && amount <= locker.gold) {
                    locker.gold-=amount;
                    VDA->gold+=amount;
                    updbtv(&locker);
                    prfmsg(GOODLGG);
               }
               else {
                    prfmsg(BADLGG);
               }
          }
          else {
               prfmsg(SORYLOKD);
          }
     }
     else {
          prfmsg(BADLOKR);
     }
     rstbtv();
}

/* Withdraw food from the locker. */
void get_food(int amount,int number)
{
     setbtv(gamebb);
     strcpy(locker.key,spr("L%5s",spr("%d",number)));
     if (acqbtv(&locker,locker.key,0)) {
          if (!locker.locked) {
               if (amount > 0 && amount <= locker.food) {
                    locker.food-=amount;
                    VDA->food+=amount;
                    updbtv(&locker);
                    prfmsg(GOODLGF);
               }
               else {
                    prfmsg(BADLGF);
               }
          }
          else {
               prfmsg(SORYLOKD);
          }
     }
     else {
          prfmsg(BADLOKR);
     }
     rstbtv();
}

/* Deposit gold in the locker. */
void put_gold(int amount,int number)
{
     setbtv(gamebb);
     strcpy(locker.key,spr("L%5s",spr("%d",number)));
     if (acqbtv(&locker,locker.key,0)) {
          if (!locker.locked) {
               if (amount > 0 && amount <= VDA->gold) {
                    locker.gold+=amount;
                    VDA->gold-=amount;
                    updbtv(&locker);
                    prfmsg(GOODLPG);
               }
               else {
                    prfmsg(BADLPG);
               }
          }
          else {
               prfmsg(SORYLOKD);
          }
     }
     else {
          prfmsg(BADLOKR);
     }
     rstbtv();
}

/* Deposit food in the locker. */
void put_food(int amount,int number)
{
     setbtv(gamebb);
     strcpy(locker.key,spr("L%5s",spr("%d",number)));
     if (acqbtv(&locker,locker.key,0)) {
          if (!locker.locked) {
               if (amount > 0 && amount <= VDA->food) {
                    locker.food+=amount;
                    VDA->food-=amount;
                    updbtv(&locker);
                    prfmsg(GOODLPF);
               }
               else {
                    prfmsg(BADLPF);
               }
          }
          else {
               prfmsg(SORYLOKD);
          }
     }
     else {
          prfmsg(BADLOKR);
     }
     rstbtv();
}

/* Find an empty item slot in the locker. */
int free_locker_slot(void)
{
     int i;

     for (i=1 ; i < 20 ; i++) {
          if (!locker.items[i]) {
               return(i);
          }
     }
     return(-1);
}

/* Meant for the sack, but it looks in the locker. */
int free_sack_slot(void)
{
     int i;

     for (i=1 ; i < 20 ; i++) {
          if (!locker.items[i]) {
               return(i);
          }
     }
     return(-1);
}

/* Set up a new locker for the player. */
void buy_locker(int kind)
{
     int i;

     setbtv(gamebb);
     highlock++;
     strcpy(locker.key,spr("L%5s",spr("%d",highlock)));
     strcpy(locker.userid,usaptr->userid);
     locker.gold=0;
     locker.food=0;
     for (i=0 ; i < 100 ; i++) {
          locker.items[i]=0;
     }
     locker.combo1=random_between(1L,36L);
     locker.combo2=random_between(1L,36L);
     locker.combo3=random_between(1L,36L);
     locker.unused=0;
     locker.locked=1;
     locker.size=locksize[kind];
     locker.maxgold=lockgold[kind];
     locker.maxfood=lockfood[kind];
     locker.room=VDA->room;
     prf("Ok, you own a locker, defaults set. Locker %d\n",highlock);
     prf("Combo - %d %d %d",locker.combo1,locker.combo2,locker.combo3);
     dinsbtv(&locker);
     strcpy(locker.key,spr("L%5s",spr("%d",1)));
     if (acqbtv(&locker,spr("L%5s",spr("%d",1)),0)) {
          locker.gold=highlock;
          dupdbtv(&locker);
     }
     else {
          shocst("LC: Error","Can't restore highlocker");
     }
     rstbtv();
}

/* Charge the rent due on stored goods. */
void collect_rent(void)
{
     int i;

     setbtv(gamebb);
     acqbtv(&locker,spr("L%5s",spr("%d",1)),0);
     highlock=locker.gold;
     for (i=2 ; i < highlock ; i++) {
          strcpy(locker.key,spr("L%5s",spr("%d",i)));
          acqbtv(&locker,locker.key,0);
          locker.gold-=100;
          dupdbtv(&locker);
     }
     rstbtv();
}

/* The arrays have 3 elements but are used from 1 to 3: the last one lies in the variable that follows. */
void load_locker_options(void)
{
     lockcost[1]=numopt(LKPRIC1,1,30000);
     lockgold[1]=lngopt(LKGOLD1,1L,10000000L);
     lockfood[1]=lngopt(LKFOOD1,1L,10000000L);
     locksize[1]=numopt(LKSIZE1,1,100);
     lockcost[2]=numopt(LKPRIC2,1,30000);
     lockgold[2]=lngopt(LKGOLD2,1L,10000000L);
     lockfood[2]=lngopt(LKFOOD2,1L,10000000L);
     locksize[2]=numopt(LKSIZE2,1,100);
     lockcost[3]=numopt(LKPRIC3,1,30000);
     lockgold[3]=lngopt(LKGOLD3,1L,10000000L);
     lockfood[3]=lngopt(LKFOOD3,1L,10000000L);
     locksize[3]=numopt(LKSIZE3,1,100);
}
