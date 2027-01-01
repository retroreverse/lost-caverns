/* Helpers: chance, finding players, menus, rooms on file, dice. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

char dice[7]={2,4,6,8,10,12,20};   /* the kinds of dice */

/* Empty the player's copy of the room. */
void clear_room_copy(void)
{
     setmem(VDA->exits,EXITCOPY,0);
}

/* Meant to compare the time with the opening hours; the last two tests let nearly everyone in. */
int room_is_open(void)
{
     if ((now() >= room.open && now() <= room.close) || now() >= room.close || now() <= room.open) {
          return(1);
     }
     return(0);
}

/* Roll a value between the given bounds. */
long random_between(long low,long high)
{
     if (high <= low) {
          return(low);
     }
     else {
          return(lngrnd(low,high));
     }
}

/* Take the items a spell needs out of the sack. */
int use_components(void)
{
     int i;
     int found;  /* Matching entry located */
     int n;
     char before[40];  /* Before */

     movmem(VDA->sack,before,40);
     for (n=0 ; n < 8 ; n++) {
          found=0;
          i=0;
          while (i < 20 && !found) {
               if (!spell.items[n]) {
                    found=1;
               }
               else if (spell.items[n] == VDA->sack[i]) {
                    found=1;
                    VDA->sack[i]=0;
               }
               i++;
          }
          if (!found) {
               n=8;
          }
     }
     return(found);
}

/* Locate a player by name. */
int find_player(int *chan)
{
     return(find_player_word(chan,1));
}

/* Find a player in the room by "#channel" or by the start of the name; returns how many match. */
int find_player_word(int *chan,int word)
{
     int found;  /* Matching entry located */

     found=0;
     if (*margv[word] == '#') {
          othusn=atol(margv[word]+1);
          if (othusn >= 0 && othusn < nterms && in_room(othusn,VDA->room) && usrnum != othusn) {
               *chan=othusn;
               return(1);
          }
     }
     rstrin();
#ifdef GCWINNT
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
#else
     for (othusp=user,othusn=0 ; othusn < nterms ; othusn++,othusp++) {
#endif
          if (sameto(margv[word],VDP(othusn)->name) && in_room(othusn,VDA->room) && usrnum != othusn) {
               found++;
               *chan=othusn;
          }
     }
     parsin();
     return(found);
}

/* Find the player at the start of the line, a name of one or more words; returns the text after it. */
char *split_name(char *name,int word,int scope,int *found)
{
     int i;
     char *text;  /* Message contents */
     int matches;  /* Number of matching entries */

     for (i=0 ; margc > i ; i++) {
          *margn[i]=0;
     }
     if (!(*found=match_name(name,scope,0))) {
          text=margn[word];
          if (text[-1] == ':') {
               text[-1]=0;
               *found=match_name(name,scope,2);
               if (margc-1 != word) {
                    text++;
               }
          }
          else {
               text="";
          }
          rstrin();
     }
     else if (*found == 1) {
          rstrin();
          for (i=word+1 ; margc > i ; i++) {
               text=margn[i];
               if (text[-1] == ':') {
                    text[-1]=0;
                    if (!sameto(name,VDP(othusn)->name)) {
                         text[-1]=':';
                    }
                    else {
                         i++;
                    }
                    break;
               }
               *text=0;
               matches=sameto(name,VDP(othusn)->name);
               if (margc-1 > i) {
                    *text=' ';
               }
               if (!matches) {
                    break;
               }
          }
          text=margc == i ? "" : margv[i];
     }
     else {
          rstrin();
          if ((text=strchr(name,':')) == NULL) {
               *margn[word]=0;
               *found=-1;
               text="";
          }
          else {
               *text=0;
               if (*++text != 0) {
                    text++;
               }
               *found=match_name(name,scope,2);
          }
     }
     return(text);
}

/* How many players have this name?  Scope 0: on the system, 1: in the game, 2: in the room. */
int match_name(char *name,int scope,int exact)
{
     int count;  /* Number of entries */
     int last;  /* Last */

     count=0;
#ifdef GCWINNT
     for (othusn=0 ; othusn < nterms ; othusn++) {
          othusp=usroff(othusn);
#else
     for (othusn=0,othusp=user ; othusn < nterms ; othusn++,othusp++) {
#endif
          othuap=uacoff(othusn);
          switch (scope) {
          case 2:
               if (VDP(othusn)->room != VDA->room) {
                    break;
               }
          case 1:
               if (othusp->state != usrptr->state) {
                    break;
               }
          case 0:
#ifdef GCWINNT
               if (!(othusp->flags&INVISB) && othusp->usrcls >= SUPLON && sameto(name,VDP(othusn)->name)) {
#else
               if (!(othusp->flags&INVISB) && othusp->class >= SUPLON && sameto(name,VDP(othusn)->name)) {
#endif
                    if (exact && sameas(name,VDP(othusn)->name)) {
                         return(1);
                    }
                    last=othusn;
                    count++;
               }
          }
     }
     if (count == 1) {
          othusn=last;
#ifdef GCWINNT
          othusp=usroff(last);
#else
          othusp=&user[last];
#endif
          othuap=uacoff(othusn);
     }
     return(count);
}

/* Print the item editor menu. */
void show_item_menu(void)
{
     btumil(usrnum,255);
     prfmsg(usrptr->substt=IEDWHT,ITMV->name,ITMV->offense,ITMV->defense,ITMV->weight,ITMV->level,ITMV->energy,kinds[ITMV->body],ITMV->desc,ITMV->breaks);
}

/* Show the main game choices. */
void show_main_menu(void)
{
     prfmsg(usrptr->substt=GAMMNU);
     if (hasmkey(MOVEOP)) {
          prfmsg(GAMMN2);
     }
     if (hasmkey(MONSOP)) {
          prfmsg(GAMMN3);
     }
     if (hasmkey(ITEMOP)) {
          prfmsg(GAMMN4);
     }
     if (hasmkey(SPLLOP)) {
          prfmsg(GAMMN5);
     }
     if (hasmkey(HELPOP)) {
          prfmsg(GAMMN55);
     }
     prfmsg(GAMMN6);
}

/* The routine that makes the activation code is kept apart. */
#include "lcactiv.h"

/* A limited license would give its number of users here. */
int licensed_users(void)
{
     return(0);
}

/* Close module resources at shutdown. */
void shut_down(void)
{
     clsmsg(gamemb);
     clsbtv(roombb);
     clsbtv(plyrbb);
     clsbtv(gamebb);
     close_scores();
}

/* A user's account is deleted: so is the character. */
void delete_account(char *userid)
{
     setbtv(plyrbb);
     if (acqbtv(NULL,userid,0)) {
          delbtv();
     }
     rstbtv();
     delete_score(userid);
}

/* The editor is done with the text of a new room. */
LC_INT new_room_edited(LC_INT quit)
{
     usrptr->state=chrstt;
     if (quit != 256) {
          add_room(VDA->rmclass);
     }
     enter_room();
     output(usrnum);
     return(1);
}

/* Finish the monster editor. */
LC_INT monster_edited(LC_INT quit)
{
     setbtv(gamebb);
     acqbtv(&monster,spr("M%3s%5s",spr("%d",MONV->class),spr("%d",MONV->number)),0);
     if (quit == 256) {
          strcpy(MONV->desc,monster.desc);
     }
     else {
          strcpy(monster.desc,MONV->desc);
          updbtv(&monster);
     }
     usrptr->state=chrstt;
     usrptr->substt=MONEDW;
     return(1);
}

/* Finish the item editor. */
LC_INT item_edited(LC_INT quit)
{
     setbtv(gamebb);
     setmbk(gamemb);
     acqbtv(&item,spr("I%5s",spr("%d",ITMV->number)),0);
     if (quit == 256) {
          strcpy(ITMV->desc,item.desc);
     }
     usrptr->state=chrstt;
     usrptr->substt=IEDWHT;
     show_item_menu();
     output(usrnum);
     return(1);
}

/* Insert a new room. */
void add_room(char class)
{
     setbtv(roombb);
     setmbk(gamemb);
     room.number=VDA->room;
     if (!acqbtv(&room,spr("%8s",spr("%d",room.number)),0)) {
          setmem(&room,sizeof(room),0);
          movmem(vdaptr,&room.number,ROOMCOPY);
          strcpy(room.key,spr("%8s",spr("%d",room.number)));
          if (numopt(RMCLSS,-1,255) == -1) {
               room.class=class;
          }
          else {
               room.class=numopt(RMCLSS,-1,255);
          }
          strcpy(room.creator,usaptr->userid);
          insbtv(&room);
     }
     rstmbk();
     rstbtv();
}

/* Write `room` as it is. */
void update_room(void)
{
     setbtv(roombb);
     if (acqbtv(NULL,spr("%8s",spr("%d",room.number)),0)) {
          updbtv(&room);
     }
     rstbtv();
}

/* Write the player's copy of the room, with the player as its creator. */
void save_room(void)
{
     setbtv(roombb);
     room.number=VDA->room;
     if (acqbtv(&room,spr("%8s",spr("%d",room.number)),0)) {
          setmem(&room,sizeof(room),0);
          movmem(vdaptr,&room.number,ROOMCOPY);
          strcpy(room.key,spr("%8s",spr("%d",room.number)));
          strcpy(room.creator,usaptr->userid);
          room.flags=VDA->rmflags;
          updbtv(&room);
     }
     rstbtv();
}

/* Only letters, and single spaces. */
int valid_name(char *name)
{
     char *p;

     for (p=name ; *p != 0 ; p++) {
          if (((*p > 'Z' || *p < 'A') && (*p > 'z' || *p < 'a') && *p != ' ') || (*p == ' ' && p[1] == ' ')) {
               return(0);
          }
     }
     return(1);
}

/* A dice code is the count times 6 plus the kind of die. */
int roll_dice(int dicecode)
{
     int i;
     int total;  /* Total */
     int count;  /* Number of entries */
     int sides;  /* Sides */

     count=(dicecode/6)+1;
     sides=die_sides(dicecode);
     i=0;
     total=0;
     while (i < count) {
          total+=(int)random_between(1L,(sides+1));
          i++;
     }
     return(total);
}

/* Decode the number of sides on a die. */
int die_sides(int dicecode)
{
     return(dice[(dicecode%6)]);
}

/* Format a dice code for display. */
char *dice_text(int dicecode)
{
     int count;  /* Number of entries */
     int sides;  /* Sides */

     count=(dicecode/6);
     sides=die_sides(dicecode%6);
     return(spr("%dd%d",count,sides));
}

/* "2d8" to a dice code; 0 if it is wrong. */
int parse_dice(char *text)
{
     char *p;
     int dicecode;  /* Dicecode */
     int count;  /* Number of entries */
     int kind;  /* Kind */

     p=vdatmp;
     while (*text != 'd' && *text != 'D') {
          if (*text < '0' || *text > '9') {
               return(0);
          }
          *p++=*text++;
     }
     *p=0;
     text++;
     count=atol(vdatmp);
     p=vdatmp;
     while (*text != 0) {
          if (*text < '0' || *text > '9') {
               return(0);
          }
          *p++=*text++;
     }
     *p=0;
     if ((kind=die_kind(vdatmp)) == -1) {
          return(0);
     }
     dicecode=kind+count*6;
     return(dicecode);
}

/* Identify the die type. */
int die_kind(char *text)
{
     int i;
     int sides;  /* Sides */

     sides=atol(text);
     for (i=0 ; i < 7 ; i++) {
          if (dice[i] == sides) {
               return(i);
          }
     }
     return(-1);
}

/* The first monster, item and locker, when the files are new. */
void create_samples(void)
{
     setbtv(gamebb);
     if (!acqbtv(&monster,spr("M%3sCLASS",spr("%d",0)),0)) {
          setmem(&monster,sizeof(monster),0);
          monster.number=0;
          strcpy(monster.key,spr("M%3sCLASS",spr("%d",0)));
          strcpy(monster.name,getmsg(MONCNA));
          strcpy(monster.desc,getmsg(MONCDS));
          monster.maxhp=1;
          insbtv(&monster);
     }
     if (!acqbtv(&monster,spr("M%3s%5s",spr("%d",0),spr("%d",1)),0)) {
          setmem(&monster,sizeof(monster),0);
          monster.number=1;
          monster.class=0;
          strcpy(monster.key,spr("M%3s%5s",spr("%d",monster.class),spr("%d",monster.number)));
          strcpy(monster.name,getmsg(MONSNA));
          strcpy(monster.desc,getmsg(MONSDS));
          monster.maxhp=20;
          monster.minhp=5;
          monster.gold=50;
          monster.offense=6;
          monster.defense=2;
          monster.most=3;
          insbtv(&monster);
     }
     if (!acqbtv(&item,spr("I%5s",spr("%d",1)),0)) {
          setmem(&item,sizeof(item),0);
          item.number=1;
          strcpy(item.key,spr("I%5s",spr("%d",1)));
          strcpy(item.name,getmsg(ITMSNA));
          strcpy(item.desc,getmsg(ITMSDS));
          item.body=5;
          item.offense=7;
          item.defense=0;
          item.weight=5;
          item.level=1;
          item.energy=3;
          item.breaks=5;
          insbtv(&item);
     }
     alebtv(&item,spr("I%5s",spr("%ld",99999L)),0);
     highitem=item.number;
     if (!acqbtv(&monster,"MONSTERS",0)) {
          setmem(&monster,sizeof(monster),0);
          monster.number=monster.maxhp=0;
          strcpy(monster.key,"MONSTERS");
          monster.minhp=1;
          insbtv(&monster);
     }
     if (!acqbtv(&locker,spr("L%5s",spr("%d",1)),0)) {
          setmem(&locker,sizeof(locker),0);
          strcpy(locker.key,spr("L%5s",spr("%d",1)));
          locker.gold=1;
          insbtv(&locker);
     }
     acqbtv(&locker,spr("L%5s",spr("%d",1)),0);
     rstbtv();
}

/* Load the command definitions. */
void load_commands(void)
{
     usecmd=stgopt(USECMD);
     usrcmd=stgopt(USRCMD);
     shopadd=stgopt(SHOPADD);
     dropcmd=stgopt(DROPCMD);
     givecmd=stgopt(GIVECMD);
     ridecmd=stgopt(RIDECMD);
     dbugcmd=stgopt(DBUGCMD);
     nummcmd=stgopt(NUMMCMD);
     wipecmd=stgopt(WIPECMD);
     wipacmd=stgopt(WIPACMD);
     clercmd=stgopt(CLERCMD);
     cleracmd=stgopt(CLERACMD);
     warpcmd=stgopt(WARPCMD);
     shopcmd=stgopt(SHOPCMD);
     shopdcmd=stgopt(SHOPDCMD);
     showcmd=stgopt(SHOWCMD);
     editcmd=stgopt(EDITCMD);
     edmdcmd=stgopt(EDMDCMD);
     highcmd=stgopt(HIGHCMD);
     aacmd=stgopt(AACMD);
     invcmd=stgopt(INVCMD);
     entcmd=stgopt(ENTCMD);
     statcmd=stgopt(STATCMD);
     stat2cmd=stgopt(STAT2CMD);
     yellcmd=stgopt(YELLCMD);
     yell2cmd=stgopt(YELL2CMD);
     get2cmd=stgopt(GET2CMD);
     getcmd=stgopt(GETCMD);
     reacmd=stgopt(REACMD);
     rea2cmd=stgopt(REA2CMD);
     vercmd=stgopt(VERCMD);
     buycmd=stgopt(BUYCMD);
     castcmd=stgopt(CASTCMD);
     lcmd=stgopt(LCMD);
     lookcmd=stgopt(LOOKCMD);
     acmd=stgopt(ACMD);
     atcmd=stgopt(ATCMD);
     hlp2cmd=stgopt(HLP2CMD);
     hlpcmd=stgopt(HLPCMD);
     cookcmd=stgopt(COOKCMD);
     hpcmd=stgopt(HPCMD);
     foodcmd=stgopt(FOODCMD);
     expcmd=stgopt(EXPCMD);
     sackcmd=stgopt(SACKCMD);
     eqcmd=stgopt(EQCMD);
     goldcmd=stgopt(GOLDCMD);
     stat3cmd=stgopt(STAT3CMD);
     spwncmd=stgopt(SPWNCMD);
     suiccmd=stgopt(SUICCMD);
     fleecmd=stgopt(FLEECMD);
     blkcmd=stgopt(BLKCMD);
     olkcmd=stgopt(OLKCMD);
     llkcmd=stgopt(LLKCMD);
     hlkcmd=stgopt(HLKCMD);
     lkrtcmd=stgopt(LKRTCMD);
     delrmcmd=stgopt(DELRMCMD);
     delplcmd=stgopt(DELPLCMD);
}

/* Points for killing `monster`. */
long kill_experience(void)
{
     long points;  /* Points */

     points=random_between(monster.minhp,monster.maxhp);
     points=points*monster.offense/15+points*monster.defense/15+points/4+1;
     return(points);
}
