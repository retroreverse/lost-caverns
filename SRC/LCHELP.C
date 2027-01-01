/* Help texts: the editor and the commands that show them. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Process edits to a help topic. */
void edit_help(void)
{
     int type;  /* Record type code */
     unsigned value;  /* Numeric value being processed */

     switch (usrptr->substt) {
     case HLPMNU:
          if (margc != 1) {
               prfmsg(HLPMNU);
          }
          else if (sameas(margv[0],"x")) {
               show_main_menu();
          }
          else if (sameas(margv[0],"1")) {
               prfmsg(HELPLIST);
               strcpy(session->topic,"");
               strcpy(vdaptr,"");
               begin_polling(usrnum,list_all_help);
          }
          else if (sameas(margv[0],"2")) {
               setmem(vdaptr,sizeof(struct help),0);
               session->flags&=~S_EDITING;
               prfmsg(usrptr->substt=HELPTYPE);
          }
          else if (sameas(margv[0],"3")) {
               session->flags|=S_EDITING;
               prfmsg(usrptr->substt=HELPTYPE);
          }
          else if (sameas(margv[0],"4")) {
               session->flags|=S_DELETING;
               session->flags&=~S_EDITING;
               prfmsg(usrptr->substt=HELPTYPE);
          }
          else {
               prfmsg(HLPMNU);
          }
          break;
     case HELPTYPE:
          if (margc == 1 && sameas(margv[0],"x")) {
               show_main_menu();
               usrptr->substt=GAMMNU;
          }
          else if (margc == 1 && (type=atol(margv[0])) >= 1 && type <= 3) {
               HLPV->type=type;
               if (type > 1) {
                    prfmsg(usrptr->substt=HELPROOM);
               }
               else {
                    btumil(usrnum,18);
                    prfmsg(usrptr->substt=HELPWORD);
               }
          }
          else {
               prfmsg(HELPTYPE);
          }
          break;
     case HELPROOM:
          if (margc == 1 && sameas(margv[0],"x")) {
               show_main_menu();
               usrptr->substt=GAMMNU;
          }
          else if (!margc) {
               prfmsg(HELPROOM);
          }
          else {
               HLPV->room=atol(margv[0]);
               btumil(usrnum,18);
               prfmsg(usrptr->substt=HELPWORD);
          }
          break;
     case HELPWORD:
          setbtv(helpbb);
          if (margc == 1 && sameas(margv[0],"x")) {
               show_main_menu();
               usrptr->substt=GAMMNU;
          }
          else if (!margc || inplen > 18) {
               prfmsg(HELPWORD);
          }
          else if (acqbtv(NULL,help_key(),0)) {
               if (session->flags&S_EDITING) {
                    acqbtv(vdaptr,help_key(),0);
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else if (session->flags&S_DELETING) {
                    delbtv();
                    prfmsg(HELPDEL);
                    prfmsg(usrptr->substt=HLPMNU);
               }
               else {
                    prfmsg(HELPALRD);
               }
          }
          else {
               rstrin();
               stzcpy(&HLPV->key[30],strupr(margv[0]),18);
               parsin();
               strcpy(vdaptr,help_key());
               btumil(usrnum,3);
               prfmsg(usrptr->substt=HELPLVL);
          }
          rstbtv();
          break;
     case HELPLVL:
          if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    show_main_menu();
                    usrptr->substt=GAMMNU;
               }
          }
          else if (!margc) {
               prfmsg(HELPLVL);
          }
          else {
               btumil(usrnum,255);
               HLPV->level=atol(margv[0]);
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else if (HLPV->type == 3) {
                    prfmsg(usrptr->substt=HELPNEWR);
               }
               else {
                    clsmask=0;
                    prfmsg(usrptr->substt=HELPCLS);
               }
          }
          break;
     case HELPNEWR:
          if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    show_main_menu();
                    usrptr->substt=GAMMNU;
               }
          }
          else if (!margc) {
               HLPV->newroom=HLPV->room;
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    btumil(usrnum,255);
                    clsmask=0;
                    prfmsg(usrptr->substt=HELPCLS);
               }
          }
          else {
               btumil(usrnum,255);
               HLPV->newroom=atol(margv[0]);
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    clsmask=0;
                    prfmsg(usrptr->substt=HELPCLS);
               }
          }
          break;
     case HELPCLS:
          if (margc == 1 && sameas(margv[0],"ALL")) {
               HLPV->classes=ALL_BITS;
               clsmask=HLPV->classes;
               prfmsg(HELPCLS);
          }
          else if (margc == 1 && sameas(margv[0],"NONE")) {
               HLPV->classes=0;
               clsmask=HLPV->classes;
               prfmsg(HELPCLS);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    show_main_menu();
                    usrptr->substt=GAMMNU;
               }
          }
          else if (margc == 1 && (value=atol(margv[0])) <= 24) {
               HLPV->classes^=(1L<<(value-1));
               clsmask=HLPV->classes;
               prfmsg(HELPCLS);
          }
          else if (!margc) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    racemask=0;
                    prfmsg(usrptr->substt=HELPRAC);
               }
          }
          else {
               clsmask=HLPV->classes;
               prfmsg(HELPCLS);
          }
          break;
     case HELPRAC:
          if (margc == 1 && sameas(margv[0],"ALL")) {
               HLPV->races=ALL_BITS;
               racemask=HLPV->races;
               prfmsg(HELPRAC);
          }
          else if (margc == 1 && sameas(margv[0],"NONE")) {
               HLPV->races=0;
               racemask=HLPV->races;
               prfmsg(HELPRAC);
          }
          else if (margc == 1 && sameas(margv[0],"x")) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    show_main_menu();
                    usrptr->substt=GAMMNU;
               }
          }
          else if (margc == 1 && (value=atol(margv[0])) <= 24) {
               HLPV->races^=(1L<<(value-1));
               racemask=HLPV->races;
               prfmsg(HELPRAC);
          }
          else if (!margc) {
               if (session->flags&S_EDITING) {
                    prfmsg(usrptr->substt=HLPEDMNU);
               }
               else {
                    bgnedt(msgbyts+1,HLPV->text,NULL,0,help_edited,8);
               }
          }
          else {
               racemask=HLPV->races;
               prfmsg(HELPRAC);
          }
          break;
     case HLPEDMNU:
          if (margc == 1 && sameas(margv[0],"x")) {
               setbtv(helpbb);
               upvbtv(vdaptr,strlen(HLPV->text)+sizeof(struct help));
               rstbtv();
               prfmsg(usrptr->substt=HLPMNU);
          }
          else if (margc == 1 && sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=HELPNEWR);
          }
          else if (margc == 1 && sameas(margv[0],"2")) {
               prfmsg(usrptr->substt=HELPLVL);
          }
          else if (margc == 1 && sameas(margv[0],"3")) {
               clsmask=HLPV->classes;
               prfmsg(usrptr->substt=HELPCLS);
          }
          else if (margc == 1 && sameas(margv[0],"4")) {
               racemask=HLPV->races;
               prfmsg(usrptr->substt=HELPRAC);
          }
          else if (margc == 1 && sameas(margv[0],"5")) {
               bgnedt(msgbyts+1,HLPV->text,NULL,0,help_edited,8);
          }
          else {
               prfmsg(HLPEDMNU);
          }
          break;
     }
     output(usrnum);
}

/* Lists one keyword each time it is polled. */
void list_help(void)
{
     setbtv(helpbb);
     setmbk(gamemb);
     session=&sessions[usrnum];
     if (agtbtv(&help,session->topic,0)) {
          if (help.type == 1 && VDA->level >= help.level && (help.races&(long)(1<<VDA->race)) && (help.classes&(long)(1<<VDA->class))) {
               prfmsg(HLPLSTLN);
               output(usrnum);
               clrprf();
          }
          strcpy(session->topic,help.key);
     }
     else {
          stop_polling(usrnum);
          if (usrptr->substt == GAMPRM) {
               show_prompt(usrnum);
          }
     }
     rstmbk();
     rstbtv();
}

/* Display the requested help topic. */
void show_help(void)
{
     rstrin();
     setbtv(helpbb);
     if (acqbtv(&help,strupr(margv[1]),0) && VDA->level >= help.level && (help.races&(long)(1<<VDA->race)) && (help.classes&(long)(1<<VDA->class))) {
          prfmsg(HLPSTRNG,help.text);
     }
     else {
          prfmsg(NOHELP,margv[1]);
     }
     rstbtv();
     parsin();
}

/* Enumerate all help records. */
void list_all_help(void)
{
     setbtv(helpbb);
     setmbk(gamemb);
     if (agtbtv(&help,session->topic,0)) {
          strcpy(session->topic,help.key);
          prfmsg(HELPLINE);
          output(usrnum);
          clrprf();
     }
     else {
          stop_polling(usrnum);
     }
     rstmbk();
     rstbtv();
}

/* Show help for a matching keyword. */
int show_keyword(char *key)
{
     char found;  /* Matching entry located */

     found=0;
     rstrin();
     setbtv(helpbb);
     if (acqbtv(&help,strupr(key),0) && VDA->level >= help.level && (help.races&(long)(1<<VDA->race)) && (help.classes&(long)(1<<VDA->class))) {
          prfmsg(HLPSTRNG,help.text);
          found=1;
     }
     rstbtv();
     parsin();
     return(found);
}

/* Resolve a keyword associated with this room. */
int room_keyword(void)
{
     rstrin();
     return(show_keyword(spr("%ld:%.60s",VDA->room,margv[0])));
}

/* The key of a record: "keyword", "roomKEYWORD" or "room:KEYWORD". */
char *help_key(void)
{
     rstrin();
     return(spr("%s%s%s",(HLPV->type > 1 ? spr("%ld",HLPV->room) : ""),(HLPV->type > 2 ? ":" : ""),strupr(margv[0])));
}

/* Finish editing a help record. */
LC_INT help_edited(LC_INT quit)
{
     setmbk(gamemb);
     usrptr->state=chrstt;
     if (!quit) {
          setbtv(helpbb);
          if (session->flags&S_EDITING) {
               if (acqbtv(NULL,vdaptr,0)) {
                    upvbtv(vdaptr,strlen(HLPV->text)+sizeof(struct help));
               }
               else {
                    invbtv(vdaptr,strlen(HLPV->text)+sizeof(struct help));
               }
          }
          else {
               if (acqbtv(NULL,vdaptr,0)) {
                    prfmsg(HELPBEAT);
               }
               else {
                    invbtv(vdaptr,strlen(HLPV->text)+sizeof(struct help));
               }
          }
          rstbtv();
     }
     else {
          prfmsg(OKNOSV);
     }
     if (session->flags&S_EDITING) {
          prfmsg(usrptr->substt=HLPEDMNU);
     }
     else {
          setmem(vdaptr,sizeof(struct chrvda),0);
          prfmsg(usrptr->substt=HLPMNU);
     }
     output(usrnum);
     rstmbk();
     return(1);
}
