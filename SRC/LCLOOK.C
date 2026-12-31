/* The look command. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Choose what to describe from the look command. */
void look_command(void)
{
     int n;
     int chan;  /* Selected BBS channel */

     if (margc == 3 && sameas(margv[1],"inv") && (n=atol(margv[2])) > 0 && n < 21) {
          look_sack(n-1);
     }
     else if (margc == 3 && sameas(margv[1],"item") && (n=atol(margv[2])) > 0 && n < 11) {
          look_floor(n-1);
     }
     else if (margc >= 2 && look_keyword()) {
     }
     else if (margc >= 2 && (n=find_player(&chan)) >= 1) {
          if (n == 1) {
               look_player(chan);
          }
          else {
               prfmsg(LOOKAMB,margv[1]);
          }
     }
     else if (margc == 2) {
          if ((n=atol(margv[1])) > 0 && n < 6) {
               look_monster(n-1);
          }
          else if ((n=direction(margv[1])) >= 1 && n <= 6) {
               look_next_room(VDA->exits[n-1]);
          }
          else if (n >= 7 && n <= 10) {
               look_next_room(VDA->diags[n-7]);
          }
          else {
               prfmsg(HWLOOK);
          }
     }
     else {
          prfmsg(HWLOOK);
     }
}

/* Inspect an item in the player's sack. */
void look_sack(int slot)
{
     setbtv(gamebb);
     if (!VDA->sack[slot]) {
          prfmsg(INTHRE);
     }
     else if (acqbtv(&item,spr("I%5s",spr("%d",VDA->sack[slot])),0)) {
          if (strlen(item.desc) > 1) {
               prfmsg(SHITEM,item.desc);
          }
          else {
               prfmsg(GITDSC,item.name);
          }
     }
     else {
          prfmsg(MIRAGE);
          VDA->sack[slot]=0;
          save_player();
     }
     rstbtv();
}

/* Inspect an item lying in the room. */
void look_floor(int slot)
{
     setbtv(gamebb);
     if (!VDA->items[slot]) {
          prfmsg(INTHRE);
     }
     else if (acqbtv(&item,spr("I%5s",spr("%d",VDA->items[slot])),0)) {
          if (strlen(item.desc) > 1) {
               prfmsg(SHITEM,item.desc);
          }
          else {
               prfmsg(GITDSC,item.name);
          }
     }
     else {
          prfmsg(MIRAGE);
          VDA->items[slot]=0;
          save_room();
     }
     rstbtv();
}

/* Describe a monster in the room. */
void look_monster(int place)
{
     if (!VDA->mon[place]) {
          prfmsg(MNTHRE);
     }
     else if (acqbtv(&monster,spr("M%3s%5s",spr("%d",VDA->moncls[place]),spr("%d",VDA->mon[place])),0)) {
          if (strlen(monster.desc) > 1) {
               prfmsg(SHMONS,monster.desc);
          }
          else {
               prfmsg(GMNDSC,monster.name);
          }
     }
}

/* Show what lies beyond an exit. */
void look_next_room(long number)
{
     if (!number) {
          prfmsg(HIWALL);
     }
     else {
          look_at_room(number);
     }
}

/* Inspect another character. */
void look_player(int chan)
{
     prfmsg(LKNATY,VDA->name);
     output(chan);
     describe_player(chan);
}

/* Show the caller's own appearance. */
void look_self(void)
{
     describe_player(usrnum);
}

/* Look up a description by keyword. */
int look_keyword(void)
{
     return(show_keyword(spr("%ld%.60s",VDA->room,strupr(margv[1]))));
}

/* Format the visible details of a character. */
void describe_player(int chan)
{
     char sex[8];  /* Character sex */
     char possessive[4];  /* Possessive */
     char pronoun[4];  /* Pronoun */

     prfmsg(SHWPLY,VDP(chan)->name,VDP(chan)->height,races[VDP(chan)->race],VDP(chan)->level,classes[VDP(chan)->class]);
     switch (VDP(chan)->sex) {
     case 'M':
          strcpy(sex,"Male");
          strcpy(possessive,"His");
          strcpy(pronoun,"He");
          break;
     case 'F':
          strcpy(sex,"Female");
          strcpy(possessive,"Her");
          strcpy(pronoun,"She");
          break;
     case 'O':
          strcpy(sex,"Other");
          strcpy(possessive,"Its");
          strcpy(pronoun,"It");
     }
     if (usrnum == chan) {
          strcpy(possessive,"Your");
          strcpy(pronoun,"You");
     }
     if (VDP(chan)->str >= 99) {
          prfmsg(SHWPL2,pronoun,strength[19]);
     }
     else if (VDP(chan)->str < 5) {
          prfmsg(SHWPL2,pronoun,strength[0]);
     }
     else {
          prfmsg(SHWPL2,pronoun,strength[(VDP(chan)->str/5)-1]);
     }
     if (VDP(chan)->chr > 44) {
          prfmsg(SHWPL2,pronoun,charisma[7]);
     }
     else if (VDP(chan)->chr < 5) {
          prfmsg(SHWPL2,pronoun,charisma[0]);
     }
     else {
          prfmsg(SHWPL2,pronoun,charisma[(VDP(chan)->chr/5)-1]);
     }
     if (VDP(chan)->intel > 49) {
          prfmsg(SHWPL3,pronoun,smarts[4]);
     }
     else {
          prfmsg(SHWPL3,pronoun,smarts[(VDP(chan)->intel/10)]);
     }
}
