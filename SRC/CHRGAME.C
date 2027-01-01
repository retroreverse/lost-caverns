/* Lost Caverns 1.19 for The Major BBS / Worldgroup (Cheersoft): start-up, the menus and the room editor's input. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

char *kinds[9]={"Not Wearable","Head","Neck","Upper Body","Lower Body","Hand","Hands","Feet","Forearm"}; /* where an item is worn */
char attcnt=0;                     /* counts attack_task() up to attrate */
int nummons=0;                     /* monsters in all rooms */
struct module chrgame={  /* Module callback table */
     "",
     login_message,
     play,
     dfsthn,
     NULL,
     NULL,
     hang_up,
     midnight,
     delete_account,
     shut_down
};
long modrsv[9]={0};                /* never used */
long lastclr=0;                    /* time of the last attack_task() */
char sholon=0;                     /* show the logon message */
struct btvblk *gamebb=0;           /* CHRMMI.DAT */
struct btvblk *highbb=0;           /* CHRHIGH.DAT */
struct btvblk *roombb=0;           /* CHRROOM.DAT */
struct btvblk *plyrbb=0;           /* CHRPLYR.DAT */
struct btvblk *helpbb=0;           /* CHRGHLP.DAT */
#ifdef GCWINNT
HMCVFILE gamemb=0;  /* Game message file */
#else
FILE *gamemb=0;  /* Game message file */
#endif
char actcode[11]={0};              /* made by make_actcode() */
char regist;                       /* 1: registered */
unsigned highitem;                 /* highest item number */
char monanger;                     /* seconds between the attacks of monsters */
char attrate;  /* Interval between attack updates */
int curclass;                      /* number of monster classes */
long highlock;                     /* highest locker number */
long highroom;                     /* highest room number */
int chrstt;                        /* the module's state number */
int maxusers;  /* Player limit */
int hlthst;                        /* most health of a new character */
int maxrac;  /* Race count limit */
int maxcls;  /* Class count limit */
int wipecyc;                       /* seconds between two rooms when all are wiped */
int goldxch;                       /* gold for a platinum piece */
int platxch;                       /* gold given for one */
int goldstar;                      /* gold and platinum of a new character */
int platstar;  /* Starting platinum balance */
long cntwip;                       /* next room to wipe */
long cntclr;                       /* next room to clear */
int monrsv;                        /* never used */
int monbir;                        /* seconds between new monsters */
int monrat;                        /* monsters per room */
int maxmons;  /* Limit on active monsters */
int movefreq;                      /* a monster wanders once in so many times */
char *classes[25];                 /* texts from the message file */
char *races[25];  /* Race names */
char *dfspsc;                      /* a spell works, a spell fails */
char *dfspfl;  /* Default spell failure message */
char *splrng[5];  /* Spell range descriptions */
char *spltyp[23];  /* Spell effect names */
char *bodypart[10];  /* Equipment slot names */
char *strength[20];  /* Strength descriptions */
char *smarts[5];  /* Intelligence descriptions */
char *charisma[8];  /* Charisma descriptions */
char *wornon[10];  /* Body locations for equipment */
char *dirstg[11];                  /* directions, long and short */
char *shtstg[11];  /* Short direction names */
int lockcost[3];                   /* read, but never charged */
int locksize[3];  /* Item capacity by locker tier */
long lockgold[3];  /* Gold limit by locker tier */
long lockfood[3];  /* Food limit by locker tier */
char cmdrsv[14];                   /* never used */
char *shopadd;                     /* the words of the commands */
char *dropcmd;  /* Command word from DROPCMD */
char *ridecmd;  /* Command word from RIDECMD */
char *dbugcmd;  /* Command word from DBUGCMD */
char *nummcmd;  /* Command word from NUMMCMD */
char *wipecmd;  /* Command word from WIPECMD */
char *wipacmd;  /* Command word from WIPACMD */
char *warpcmd;  /* Command word from WARPCMD */
char *shopcmd;  /* Command word from SHOPCMD */
char *shopdcmd;  /* Command word from SHOPDCMD */
char *showcmd;  /* Command word from SHOWCMD */
char *editcmd;  /* Command word from EDITCMD */
char *edmdcmd;  /* Command word from EDMDCMD */
char *highcmd;  /* Command word from HIGHCMD */
char *aacmd;  /* Command word from AACMD */
char *invcmd;  /* Command word from INVCMD */
char *entcmd;  /* Command word from ENTCMD */
char *statcmd;  /* Command word from STATCMD */
char *stat2cmd;  /* Command word from STAT2CMD */
char *yellcmd;  /* Command word from YELLCMD */
char *yell2cmd;  /* Command word from YELL2CMD */
char *get2cmd;  /* Command word from GET2CMD */
char *getcmd;  /* Command word from GETCMD */
char *reacmd;  /* Command word from REACMD */
char *rea2cmd;  /* Command word from REA2CMD */
char *vercmd;  /* Command word from VERCMD */
char *hlp2cmd;  /* Command word from HLP2CMD */
char *buycmd;  /* Command word from BUYCMD */
char *castcmd;  /* Command word from CASTCMD */
char *lcmd;  /* Command word from LCMD */
char *lookcmd;  /* Command word from LOOKCMD */
char *acmd;  /* Command word from ACMD */
char *atcmd;  /* Command word from ATCMD */
char *hlpcmd;  /* Command word from HLPCMD */
char *cookcmd;  /* Command word from COOKCMD */
char *hpcmd;  /* Command word from HPCMD */
char *foodcmd;  /* Command word from FOODCMD */
char *expcmd;  /* Command word from EXPCMD */
char *sackcmd;  /* Command word from SACKCMD */
char *eqcmd;  /* Command word from EQCMD */
char *goldcmd;  /* Command word from GOLDCMD */
char *stat3cmd;  /* Command word from STAT3CMD */
char *clercmd;  /* Command word from CLERCMD */
char *cleracmd;  /* Command word from CLERACMD */
char *givecmd;  /* Command word from GIVECMD */
char *spwncmd;  /* Command word from SPWNCMD */
char *usrcmd;  /* Command word from USRCMD */
char *suiccmd;  /* Command word from SUICCMD */
char *fleecmd;  /* Command word from FLEECMD */
char *usecmd;  /* Command word from USECMD */
char *hlkcmd;  /* Command word from HLKCMD */
char *olkcmd;  /* Command word from OLKCMD */
char *llkcmd;  /* Command word from LLKCMD */
char *blkcmd;  /* Command word from BLKCMD */
char *lkrtcmd;  /* Command word from LKRTCMD */
char *delrmcmd;  /* Command word from DELRMCMD */
char *delplcmd;  /* Command word from DELPLCMD */
struct session *sessions;          /* one for each channel */
struct session *session;           /* of the current user */
struct monster monster;            /* the records read last */
struct room room;  /* Working copy of the room record */
struct help help;  /* Working copy of the help record */
struct move move;  /* Working copy of the move record */
struct spell spell;  /* Working copy of the spell record */
struct player player;  /* Working copy of the player record */
struct shop shop;  /* Working copy of the shop record */
struct item item;  /* Working copy of the item record */
struct locker locker;  /* Working copy of the locker record */

/* Start-up: register the module, read the options, open the files. */
void init__chrgame(void)
{
     int i;
     char *code;  /* Operation code */

     stzcpy(&chrgame,gmdnam("CHRGAME.MDF"),25);
     chrstt=register_module(&chrgame);
     gamemb=opnmsg("chrgame.mcv");
     code=stgopt(ACTCOD);
     open_scores();
     register_textvars();
     load_commands();
     for (i=0 ; i < 25 ; i++) {
          classes[i]=stgopt(SCLSS1+i);
          races[i]=stgopt(SRACE1+i);
     }
     dfspsc=stgopt(DFSPSC);
     dfspfl=stgopt(DFSPFL);
     for (i=0 ; i < 5 ; i++) {
          splrng[i]=stgopt(SPLRNG1+i);
     }
     for (i=0 ; i < 23 ; i++) {
          spltyp[i]=stgopt(SPLTYP1+i);
     }
     for (i=0 ; i < 10 ; i++) {
          bodypart[i]=stgopt(BPART1A+i);
     }
     for (i=0 ; i < 20 ; i++) {
          strength[i]=stgopt(STRNG1+i);
     }
     for (i=0 ; i < 5 ; i++) {
          smarts[i]=stgopt(SINTL1+i);
     }
     for (i=0 ; i < 8 ; i++) {
          charisma[i]=stgopt(SCHRA1+i);
     }
     for (i=0 ; i < 10 ; i++) {
          wornon[i]=stgopt(BPARTY1+i);
     }
     for (i=0 ; i < 11 ; i++) {
          dirstg[i]=stgopt(UNKNNSTG+i);
     }
     for (i=0 ; i < 11 ; i++) {
          shtstg[i]=stgopt(SHTSTGX+i);
     }
     load_locker_options();
     sessions=alczer(nterms*sizeof(struct session));
     initask(attack_task);
     lastclr=hrtval();
     maxusers=licensed_users();
     make_actcode();
     if (sameas(code,actcode)) {
          regist=1;
          shocst(spr("Lost Caverns %s Registered","1.19ß"),"(Unlimited Users) Thank you for registering!");
          maxusers=256;
     }
     else if (maxusers) {
          regist=1;
          shocst(spr("Lost Caverns %s Registered","1.19ß"),"(%d Users) Thanks for registering",maxusers);
     }
     else {
          regist=0;
          shocst(spr("Lost Caverns %s Demo","1.19ß"),"Call 908-583-8080 to register");
          maxusers=256;
     }
     roombb=opnbtv("chrroom.dat",sizeof(struct room));
     plyrbb=opnbtv("chrplyr.dat",sizeof(struct player));
     gamebb=opnbtv("chrmmi.dat",sizeof(struct move));
     msgbyts=outbsz-384;
     helpbb=opnbtv("chrghlp.dat",msgbyts+sizeof(struct help));
     dclvda(sizeof(struct chrvda)+100);
     wipecyc=numopt(WIPECY,1,20);
     goldstar=numopt(GOLDSTAR,0,30000);
     platstar=numopt(PLATSTAR,0,30000);
     goldxch=numopt(GOLDXCH,1,30000);
     platxch=numopt(PLATXCH,1,30000);
     create_first_room();
     highroom=room.number;
     create_samples();
     nummons=monster.maxhp;
     highlock=locker.gold;
     if (monster.maxhp < 0) {
          nummons=0;
     }
     curclass=monster.minhp;
     monanger=numopt(MONAGR,1,20);
     hlthst=numopt(HLTHST,20,32000);
     maxcls=numopt(MAXCLS,1,24);
     maxrac=numopt(MAXRAC,1,24);
     monbir=numopt(MONBIR,10,3600);
     monrat=numopt(MONRAT,1,40);
     maxmons=numopt(MAXMON,0,30000);
     attrate=numopt(ATTRAT,1,72);
     movefreq=numopt(MONMOVFR,1,1000);
     sholon=ynopt(SHOLON);
     rtkick(5,monster_attacks);
     rtkick(15,pass_time);
     rtkick(monbir,new_monsters);
}

/* Shown when a user logs on, if the sysop wants it. */
LC_INT login_message(void)
{
     setmbk(gamemb);
     if (sholon != 0) {
          prfmsg(LONMSG);
          output(usrnum);
     }
     rstmbk();
     return(0);
}

/* Runs all the time; about every 4000 ticks the players' queued attacks are carried out. */
void attack_task(int task)
{
     if ((lastclr+4000) < hrtval() || (lastclr-8000) > hrtval()) {
          lastclr=hrtval();
          player_attacks();
     }
}

/* A line of input from a user in the game.  Nearly every substate is the number of the message shown last. */
LC_INT play(void)
{
     unsigned users;  /* Users */
     unsigned n;

     users=0;
     setmbk(gamemb);
     session=&sessions[usrnum];
     switch (usrptr->substt) {
     case LEVEL3:
          for (n=1 ; nterms > n ; n++) {
#ifdef GCWINNT
               if (usroff(n)->state == chrstt) {
#else
               if (user[n].state == chrstt) {
#endif
                    users++;
               }
          }
          if (users <= maxusers) {
               show_main_menu();
               output(usrnum);
               break;
          }
          prfmsg(CNTEXC,maxusers);
          output(usrnum);
          shocst("LC: User Counts Exceeded","Call Cheersoft to upgrade to more users");
          return(0);
     case GAMMNU:
          if (margc != 1) {
               prfmsg(MENPRO);
          }
          else if (sameas(margv[0],"x")) {
               prfmsg(GAMBYE);
               output(usrnum);
               return(0);
          }
          else if (sameas(margv[0],"?")) {
               show_main_menu();
          }
          else if (sameas(margv[0],"h")) {
               show_scores();
               show_main_menu();
          }
          else if (sameas(margv[0],"1")) {
               if (!load_player()) {
                    prfmsg(usrptr->substt=MAKCHR);
               }
               else {
                    update_armor();
                    if (VDA->room < 1 || VDA->room > highroom) {
                         VDA->room=numopt(SPLTYP23+VDA->race,1,32000);
                         prfmsg(GAMBGN);
                    }
                    VDA->lastroom=VDA->room;
                    enter_room();
               }
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(REDOCH);
               usrptr->substt=MAKCHR;
          }
          else if (sameas(margv[0],"3") && hasmkey(MOVEOP)) {
               prfmsg(usrptr->substt=MOVMNU);
          }
          else if (sameas(margv[0],"4") && hasmkey(MONSOP)) {
               prfmsg(usrptr->substt=MONMNU);
          }
          else if (sameas(margv[0],"5") && hasmkey(ITEMOP)) {
               prfmsg(usrptr->substt=ITMMNU);
          }
          else if (sameas(margv[0],"6") && hasmkey(SPLLOP)) {
               prfmsg(usrptr->substt=SPLMNU);
          }
          else if (sameas(margv[0],"7") && hasmkey(HELPOP)) {
               prfmsg(usrptr->substt=HLPMNU);
          }
          else {
               show_main_menu();
          }
          output(usrnum);
          break;
     case GAMPRM:
          play_command();
          break;
     case MAKERM:
          if (margc == 1 && sameas(margv[0],"y")) {
               if (next_room()) {
                    prfmsg(OOPSNO);
                    prfmsg(usrptr->substt=GAMPRM);
                    show_prompt(usrnum);
                    break;
               }
               highroom=highroom+1;
               if (!load_room()) {
                    return(0);
               }
               connect_room(highroom);
               VDA->room=highroom;
               VDA->dir=0;
               next_free_exit();
               prfmsg(usrptr->substt=ROOMDIR);
               output(usrnum);
               break;
          }
          if (!margc) {
               break;
          }
          enter_room();
          break;
     case ENTDES:
          if (inplen < 5) {
               prfmsg(TOOSHT);
               prfmsg(ENTDES);
               output(usrnum);
               break;
          }
          if (inplen > 39) {
               prfmsg(TOOLNG);
               prfmsg(ENTDES);
               output(usrnum);
               break;
          }
          rstrin();
          strcpy(VDA->rmname,margv[0]);
          if (VDA->flags&P_EDITING) {
               save_room();
               parsin();
               prfmsg(usrptr->substt=WHTEDTM);
               output(usrnum);
               break;
          }
          parsin();
          setmem(VDA->desc,401,0);
          bgnedt(400,VDA->desc,NULL,0,new_room_edited,0);
          output(usrnum);
          break;
     case WHTEDTM:
          VDA->flags|=P_EDITING;
          if (sameas(margv[0],"x")) {
               VDA->flags&=~P_EDITING;
               prfmsg(OKLVED);
               load_room();
               prfmsg(usrptr->substt=GAMPRM);
               show_prompt(usrnum);
          }
          else if (sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=WHTEDTM1);
          }
          else if (sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=WHTEDTM2);
          }
          else if (sameas(margv[0],"3")) {
               prfmsg(usrptr->substt=ENTDES);
               btumil(usrnum,39);
          }
          else if (sameas(margv[0],"4")) {
               prfmsg(usrptr->substt=WHTEDTM4);
          }
          else if (sameas(margv[0],"5")) {
               bgnedt(400,VDA->desc,NULL,0,room_edited,0);
          }
          else {
               prfmsg(WHTEDTM);
          }
          output(usrnum);
          break;
     case WHTEDTM1:
          if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=WHTEDTM);
               output(usrnum);
               break;
          }
          if (margc == 1) {
               if ((n=direction(margv[0]))) {
                    VDA->dir=n;
                    prfmsg(usrptr->substt=ROOMDIR);
                    output(usrnum);
                    break;
               }
          }
          if (margc == 1 && margv[0][0] == '!') {
               if ((n=direction(&margv[0][1]))) {
                    prfmsg(OKHIDN);
                    VDA->exitflg^=HIDDEN(n-1);
                    save_room();
                    output(usrnum);
                    break;
               }
          }
          if (margc == 1 && sameas(margv[0],"go")) {
               prfmsg(usrptr->substt=WHRWRP);
               output(usrnum);
               break;
          }
          if (margc == 1 && sameas(margv[0],"warp")) {
               VDA->exitflg^=EXIT_WARP;
               prfmsg(TOGWRP,((VDA->exitflg&EXIT_WARP) ? "Warp" : "Normal"));
               save_room();
               output(usrnum);
               break;
          }
          load_room();
          prfmsg(WHTEDTM1);
          output(usrnum);
          break;
     case WHTEDTM2:
          if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=WHTEDTM);
               output(usrnum);
               break;
          }
          if (sameas(margv[0],"item")) {
               prfmsg(usrptr->substt=ITMWRP);
               output(usrnum);
               break;
          }
          if (sameas(margv[0],"lvl")) {
               prfmsg(usrptr->substt=LVLWRP);
               output(usrnum);
               break;
          }
          if (sameas(margv[0],"time")) {
               prfmsg(usrptr->substt=TIMENT);
               output(usrnum);
               break;
          }
          prfmsg(WHTEDTM2);
          output(usrnum);
          break;
     case WHTEDTM4:
          if (margc == 1 && sameas(margv[0],"x")) {
               prfmsg(usrptr->substt=WHTEDTM);
          }
          else if (sameas(margv[0],"ew")) {
               prfmsg(usrptr->substt=ENTWPM);
               btumil(usrnum,79);
          }
          else if (sameas(margv[0],"ok")) {
               prfmsg(usrptr->substt=ENTWPOK);
               btumil(usrnum,79);
          }
          else if (sameas(margv[0],"class")) {
               if (margc == 2) {
                    VDA->rmclass=atol(margv[1]);
                    prfmsg(OKRMCS,VDA->rmclass);
                    save_room();
               }
               else {
                    prfmsg(WHTEDTM4);
               }
          }
          else if (sameas(margv[0],"flags")) {
               prfmsg(usrptr->substt=RMFLAGS);
          }
          else {
               prfmsg(WHTEDTM4);
          }
          output(usrnum);
          break;
     case RMFLAGS:
          if (margc == 1 && sameas(margv[0],"1")) {
               VDA->rmflags^=RM_PEACE;
          }
          else if (margc == 1 && sameas(margv[0],"2")) {
               VDA->rmflags^=RM_TRAP;
          }
          else if (margc == 1 && sameas(margv[0],"3")) {
               VDA->rmflags^=RM_POISON;
          }
          else if (margc == 1 && sameas(margv[0],"4")) {
               VDA->rmflags^=RM_HEALING;
          }
          else if (margc == 1 && sameas(margv[0],"5")) {
               VDA->rmflags^=RM_DARK;
          }
          else if (margc == 1 && sameas(margv[0],"6")) {
               VDA->rmflags^=RM_SILENT;
          }
          else if (margc == 1 && sameas(margv[0],"7")) {
               VDA->rmflags^=RM_TIRING;
          }
          else if (margc == 1 && sameas(margv[0],"8")) {
               VDA->rmflags^=RM_LOCKERS;
          }
          else if (margc == 1 && sameas(margv[0],"X")) {
               save_room();
               prfmsg(usrptr->substt=WHTEDTM4);
               output(usrnum);
               break;
          }
          prfmsg(RMFLAGS);
          output(usrnum);
          break;
     case ENTWPM:
          if (inplen < 5) {
               prfmsg(TOOSHT);
               output(usrnum);
               break;
          }
          rstrin();
          strcpy(VDA->nomsg,margv[0]);
          save_room();
          prfmsg(usrptr->substt=WHTEDTM4);
          btumil(usrnum,255);
          output(usrnum);
          break;
     case ENTWPOK:
          if (inplen < 5) {
               prfmsg(TOOSHT);
               output(usrnum);
               break;
          }
          rstrin();
          strcpy(VDA->okmsg,margv[0]);
          save_room();
          prfmsg(usrptr->substt=WHTEDTM4);
          btumil(usrnum,255);
          output(usrnum);
          break;
     case WHRWRP:
          if (!inplen) {
               prfmsg(WHRWRP);
               output(usrnum);
               break;
          }
          if ((n=atol(margv[0])) > 0 && n <= highroom) {
               VDA->warp=n;
               prfmsg(OKFINE);
               save_room();
               load_room();
               prfmsg(usrptr->substt=WHTEDTM1);
               output(usrnum);
               break;
          }
          prfmsg(WHRWRP);
          output(usrnum);
          break;
     case ITMWRP:
          if (margc == 1) {
               if ((n=atol(margv[0])) < 30000) {
                    VDA->reqitem=n;
                    prfmsg(WRPITS);
                    save_room();
                    prfmsg(usrptr->substt=WHTEDTM2);
                    output(usrnum);
                    break;
               }
          }
          prfmsg(ITMWRP);
          output(usrnum);
          break;
     case LVLWRP:
          if (margc == 1) {
               if ((n=atol(margv[0])) < 256) {
                    VDA->minlvl=n;
                    prfmsg(LVLSET);
                    save_room();
                    prfmsg(usrptr->substt=WHTEDTM2);
                    output(usrnum);
                    break;
               }
          }
          prfmsg(LVLWRP);
          output(usrnum);
          break;
     case TIMENT:
          if (margc == 1) {
               if ((VDA->open=dctime(margv[0])) != -1) {
                    prfmsg(usrptr->substt=TIMEXT);
                    output(usrnum);
                    break;
               }
          }
          prfmsg(TIMENT);
          output(usrnum);
          break;
     case TIMEXT:
          if (margc == 1 && (VDA->close=dctime(margv[0])) != -1) {
               prfmsg(TIMSET);
               save_room();
               prfmsg(usrptr->substt=WHTEDTM2);
               output(usrnum);
               break;
          }
          prfmsg(TIMEXT);
          output(usrnum);
          break;
     case BANKSW:
     case BUYSEL:
     case OFFERB:
     case OFFERS:
     case CURGLD:
     case CURPLT:
     case ENTSHP:
          shopping();
          break;
     case CRTSPL:
     case SPLNAM:
     case SPLCLS:
     case SPLLVL:
     case SPLMGC:
     case SPLITM:
     case SPITDS:
     case SPLSUC:
     case SPLFAL:
     case SPLRNG:
     case SPELLT:
     case SPLPOT:
     case SPLSUR2:
     case SPLMNU:
     case DELSPL:
     case EDTSPL:
     case SPLEDT:
          edit_spells();
          break;
     case PYRPMT:
     case MAKCHR:
     case PYRNAM:
     case PYRSEX:
     case PYRRAC:
     case PYRCLA:
     case CHAAGN:
     case SUICASK:
          create_character();
          break;
     case MONMNU:
     case WHTMON:
     case MONMNI:
     case MONCLS:
     case MONEDT:
     case MONMXH:
     case MONMNH:
     case MONOFF:
     case MONDEF:
     case MONGRE:
     case MONALI:
     case MONGLD:
     case MONABL:
     case MONITW:
     case MONITM:
     case WHTCHN:
     case MONSUR:
     case MONEDW:
     case HOWAGR:
          edit_monsters();
          break;
     case ITMMNU:
     case WHTITM:
     case ITMEDT:
     case IEDWHT:
     case ITMOFF:
     case ITMDEF:
     case ITMWGT:
     case ITMLVL:
     case ITMENG:
     case ITMBOD:
     case ITMBRK:
     case ITMSUR:
     case ITMEAT:
     case ITMMOV:
     case ITMUSE:
     case ITMABI:
     case DELITM:
     case ITMDSR:
          edit_items();
          break;
     case MOVLVL:
     case MOVSUC:
     case MOVDMG:
     case MOVHIT:
     case MOVMIS:
     case MOVSUR:
     case MOVNAM:
     case MOVCLS:
     case MOVRAC:
     case MOVENG:
     case MOVABL:
     case MOVMNU:
     case MOVEDT:
     case WHTMOV:
     case SAVCHG:
          edit_moves();
          break;
     case ROOMDIR:
     case GOROOM:
     case SHOWRM:
          edit_exits();
          break;
     case BUYINGLK:
     case OPENLOKR:
          locker_input();
          break;
     case HLPMNU:
     case HELPTYPE:
     case HELPROOM:
     case HELPWORD:
     case HELPLVL:
     case HELPNEWR:
     case HELPCLS:
     case HELPRAC:
     case HLPEDMNU:
          edit_help();
     }
     if ((VDA->flags&P_DEBUG) && hasmkey(GAMEOP)) {
          prf("\rSubstate: %d\r",usrptr->substt);
          output(usrnum);
     }
     return(1);
}

/* A user hangs up while playing. */
void hang_up(void)
{
     if (is_playing(usrnum)) {
          if (is_stunned(usrnum)) {
               kill_player(usrnum);
          }
          else {
               save_player();
          }
          for (othusn=0 ; othusn < nterms ; othusn++) {
               if (in_game(othusn) && usrnum != othusn) {
                    prfmsg(COWARD,VDP(usrnum)->name);
                    output(othusn);
               }
          }
     }
}

/* Nightly cleanup: the rent of the lockers. */
void midnight(void)
{
     collect_rent();
}

/* A command typed at the game prompt.  What is not a command is said aloud. */
void play_command(void)
{
     int chan;  /* Selected BBS channel */

     if (!is_stunned(usrnum)) {
          if (!sysop_command() && !item_command() && !walk_command() && !player_command() && !cast_command() && !misc_command() && !try_move()) {
               rstrin();
               prf("\r");
               prfmsg(SAYOUT,VDA->name,margv[0]);
               parsin();
               usrptr->substt=GAMPRM;
               for (chan=0 ; nterms > chan ; chan++) {
                    if (in_room(chan,VDA->room) && !VDP(chan)->deaf && !(VDP(chan)->rmflags&RM_SILENT) && !VDP(chan)->stunned) {
                         output_awake(chan);
                    }
               }
               clrprf();
               for (chan=0 ; nterms > chan ; chan++) {
                    if (in_room(chan,VDA->room) && !VDP(chan)->deaf && !(VDP(chan)->rmflags&RM_SILENT) && !VDP(chan)->stunned) {
                         show_prompt(chan);
                         output_awake(chan);
                         clrprf();
                    }
               }
          }
          else if (usrptr->substt == GAMPRM && !usrptr->polrou) {
               show_prompt(usrnum);
               output(usrnum);
               clrprf();
          }
          else {
               output(usrnum);
          }
     }
     else {
          if (margc == 0) {
               VDA->lastroom=VDA->room;
               prfmsg(AREUNC,spr("%d",VDP(usrnum)->stunned*15));
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               kill_player(usrnum);
               show_main_menu();
               save_player();
               return;
          }
          else if (usrptr->substt == GAMPRM && !usrptr->polrou) {
               prfmsg(AREUNC,spr("%d",VDP(usrnum)->stunned*15));
          }
          output(usrnum);
     }
}
