/* New characters, and the commands about players. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Roll and initialize a new character. */
void create_character(void)
{
     unsigned value;  /* Numeric value being processed */

     switch (usrptr->substt) {
     case SUICASK:
          if (!sameas(margv[0],"yes")) {
               enter_room();
               break;
          }
          kill_player(usrnum);
          break;
     case MAKCHR:
          if (!sameas(margv[0],"y")) {
               show_main_menu();
               break;
          }
          setmem(vdaptr,sizeof(struct chrvda),0);
          prfmsg(usrptr->substt=PYRNAM);
          break;
     case PYRNAM:
          rstrin();
          if (margc == 1 && sameas(margv[0],"x")) {
               show_main_menu();
               break;
          }
          if (inplen < 3 || inplen > 29) {
               prfmsg(NAMSIZ);
               prfmsg(PYRNAM);
          }
          else if (!valid_name(margv[0])) {
               prfmsg(ILLCHAR);
               prfmsg(PYRNAM);
          }
          else {
               strcpy(VDA->name,margv[0]);
               prfmsg(usrptr->substt=PYRSEX);
          }
          break;
     case PYRSEX:
          if (sameas(margv[0],"m") || sameas(margv[0],"f") || sameas(margv[0],"o")) {
               VDA->sex=toupper(margv[0][0]);
               prfmsg(usrptr->substt=PYRRAC);
               break;
          }
          prfmsg(PYRSEX);
          break;
     case PYRRAC:
          if ((value=atol(margv[0])) > 0 && value <= maxrac) {
               VDA->race=value;
               prfmsg(usrptr->substt=PYRCLA);
               break;
          }
          prfmsg(PYRRAC);
          break;
     case PYRCLA:
          if ((value=atol(margv[0])) > 0 && value <= maxcls) {
               VDA->class=value;
               roll_character();
               break;
          }
          prfmsg(PYRCLA);
          break;
     case CHAAGN:
          if (sameas(margv[0],"1")) {
               prfmsg(usrptr->substt=PYRPMT);
               othusn=usrnum;
               for (value=0 ; value < 5 ; value++) {
                    prf("\r\r%d:\r",value);
                    prfmsg(USRPT0+value);
               }
               prfmsg(PYRPMTF);
               break;
          }
          if (sameas(margv[0],"2")) {
               roll_character();
               break;
          }
          prfmsg(CHAAGN);
          break;
     case PYRPMT:
          if (margc == 1 && (int)atol(margv[0]) >= 0 && (int)atol(margv[0]) < 6) {
               VDA->prompt=atol(margv[0]);
               save_player();
               prfmsg(GAMBGN);
               enter_room();
               break;
          }
          prfmsg(PYRPMT);
     }
     output(usrnum);
}

/* Verbose, whisper, help, yell, look, suicide and the statistics. */
int player_command(void)
{
     int chan;  /* Selected BBS channel */

     if (margc == 1 && sameas(margv[0],vercmd)) {
          VDA->flags^=P_VERBOSE;
          prfmsg(VERBOSA,VDA->flags&P_VERBOSE ? "On" : "Off");
          look_at_room(VDA->room);
     }
     else if (margc >= 1 && margv[0][0] == '/') {
          if (margc < 2 || margv[0][1] == 0) {
               prfmsg(HLPWHS);
          }
          else {
               whisper(&margv[0][1],0);
          }
     }
     else if ((margc >= 1 && sameas(margv[0],hlp2cmd)) || sameas(margv[0],hlpcmd)) {
          if (margc >= 2) {
               show_help();
          }
          else {
               strcpy(session->topic,"\1");
               prfmsg(AVAILHLP);
               begin_polling(usrnum,list_help);
          }
     }
     else if (margc >= 2 && (sameas(margv[0],yellcmd) || sameas(margv[0],yell2cmd))) {
          rstrin();
          prfmsg(YELLED,VDA->name,margv[1]);
          for (chan=0 ; nterms > chan ; chan++) {
               if ((is_next_to(chan,VDA->room) || in_room(chan,VDA->room)) && !VDP(chan)->deaf && !VDP(chan)->stunned && !(VDP(chan)->rmflags&RM_SILENT)) {
                    output_awake(chan);
               }
          }
     }
     else if (margc >= 1 && (sameas(margv[0],lcmd) || sameas(margv[0],lookcmd))) {
          look_command();
     }
     else if (sameas(margv[0],suiccmd)) {
          prfmsg(usrptr->substt=SUICASK);
     }
     else if (sameas(margv[0],hpcmd)) {
          prfmsg(HPTXT);
     }
     else if (sameas(margv[0],foodcmd)) {
          prfmsg(FOODTXT);
     }
     else if (sameas(margv[0],expcmd)) {
          prfmsg(EXPTXT);
     }
     else if (margc == 1 && (sameas(margv[0],statcmd) || sameas(margv[0],stat2cmd))) {
          prfmsg(CHASTAT7);
     }
     else if (sameas(margv[0],stat3cmd)) {
          prfmsg(STAT3TXT);
     }
     else if (sameas(margv[0],usrcmd)) {
          list_players();
     }
     else {
          return(0);
     }
     return(1);
}

/* "/name text" or "//channel text". */
void whisper(char *name,int word)
{
     int found;  /* Matching entry located */
     char *text;  /* Message contents */

     if (margv[0][1] == '/') {
          othusn=atol(&margv[0][2]);
          if (othusn >= 0 && othusn < nterms && VDP(othusn)->room == VDA->room) {
               if (!VDP(othusn)->deaf && !VDP(othusn)->stunned && !(VDP(othusn)->rmflags&RM_SILENT)) {
                    rstrin();
                    prfmsg(WHSTO,VDA->name,margv[1]);
                    show_prompt(usrnum);
                    output(othusn);
               }
               prfmsg(WHSSNT,VDP(othusn)->name);
               output(usrnum);
          }
     }
     else {
          text=split_name(name,word,2,&found);
          if (found == -1) {
               prfmsg(PAMBIG,name,"whisper to");
          }
          else if (!found) {
               prfmsg(WHSNHR,name);
               output(usrnum);
          }
          else if (found != 1) {
               prfmsg(AMBIGW,name);
          }
          else if (*text == 0) {
               prfmsg(HLPWHS);
          }
          else {
               if (!VDP(othusn)->deaf && !VDP(othusn)->stunned && !(VDP(othusn)->rmflags&RM_SILENT)) {
                    prfmsg(WHSTO,VDA->name,text);
                    show_prompt(usrnum);
                    output(othusn);
               }
               prfmsg(WHSSNT,VDP(othusn)->name);
               output(usrnum);
          }
     }
}

/* List the players currently in the game. */
void list_players(void)
{
     int saved;

#ifndef GCWINNT
     othusp=user;
#endif
     saved=usrnum;
     prfmsg(LSTHDR);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othuap=uacoff(othusn);
#ifdef GCWINNT
          othusp=usroff(othusn);
          switch (othusp->usrcls) {
#else
          othexp=extoff(othusn);
          switch (othusp->class) {
#endif
          case VACANT:
          case ONLINE:
          case SUPIPG:
               break;
          default:
               if (!(othusp->flags&INVISB) && (isuidc(othuap->userid[0]) || othuap->userid[0] == '(') && is_playing(othusn)) {
                    curusr(othusn);
                    prfmsg(GAMLST);
               }
          }
#ifndef GCWINNT
          othusp++;
#endif
     }
     prfmsg(LSTEND);
     curusr(saved);
     output(usrnum);
}
