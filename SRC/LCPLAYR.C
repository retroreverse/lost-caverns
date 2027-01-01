/* Players: death, temper, hunger, levels, attributes, loading and saving. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

/* Death costs a level; at level 1 the character is gone. */
void kill_player(int chan)
{
     long amount;  /* Quantity being transferred */
     int saved;

     prfmsg(DEATHWOO);
     output(chan);
     amount=(VDP(chan)->gold+random_between(15L,(VDP(chan)->level*15)));
     if ((amount+VDP(chan)->rmgold) > MAXPILE) {
          amount=MAXPILE-VDP(chan)->rmgold;
          VDP(chan)->rmgold=MAXPILE;
     }
     else {
          VDP(chan)->rmgold+=(int)amount;
     }
     if ((VDP(chan)->food+VDP(chan)->rmfood) > MAXPILE) {
          VDP(chan)->rmfood=MAXPILE;
     }
     else {
          VDP(chan)->rmfood=MAXPILE;
     }
     setbtv(roombb);
     if (acqbtv(&room,spr("%8s",spr("%ld",VDP(chan)->room)),0)) {
          room.food=VDP(chan)->rmfood;
          room.gold=VDP(chan)->rmgold;
          updbtv(&room);
     }
     rstbtv();
     saved=usrnum;
     curusr(chan);
     prfmsg(DRPGLD,spr("%ld",amount));
     tell_others(VDP(chan)->room);
     anger_room(VDP(chan)->room);
     if (VDP(chan)->level > 1) {
          VDP(chan)->deaths++;
          VDP(chan)->level--;
          VDP(chan)->exp=(((long)VDP(chan)->level*(long)(VDP(chan)->level-1))*250);
          if (VDP(chan)->str > (numopt(MINSTR,1,20)+1)) {
               VDP(chan)->str--;
          }
          if (VDP(chan)->agi > (numopt(MINAGI,1,20)+1)) {
               VDP(chan)->agi--;
          }
          if (VDP(chan)->intel > (numopt(MININT,1,20)+1)) {
               VDP(chan)->intel--;
          }
          if (VDP(chan)->chr > (numopt(MINCHR,1,20)+1)) {
               VDP(chan)->chr--;
          }
          if (VDP(chan)->wis > (numopt(MINWIS,1,20)+1)) {
               VDP(chan)->wis--;
          }
          if (VDP(chan)->con > (numopt(MINCON,1,20)+1)) {
               VDP(chan)->con--;
          }
          if (VDP(chan)->maxhp > (hlthst/3)) {
               VDP(chan)->hp=VDP(chan)->maxhp=(VDP(chan)->maxhp/10)*8-1;
          }
          VDP(chan)->food=100;
          VDP(chan)->stunned=2;
          VDP(chan)->invis=8;
          VDP(chan)->gold=0;
          VDP(chan)->temper=0;
          VDA->room=numopt(SPLTYP23+VDA->race,1,32000);
          save_player();
          enter_room();
     }
     else {
          prfmsg(FIRSTDIE);
          output(chan);
          setbtv(plyrbb);
          if (acqbtv(NULL,uacoff(chan)->userid,0)) {
               delbtv();
          }
          rstbtv();
          delete_score(uacoff(chan)->userid);
          show_main_menu();
          output(usrnum);
          clrprf();
     }
     curusr(saved);
     for (othusn=0 ; othusn < nterms ; othusn++) {
          if (in_game(othusn) && othusn != chan) {
               prfmsg(DEATHMON,VDP(chan)->name);
               output(othusn);
          }
     }
}

/* Put the player into a stunned state. */
void stun_player(int chan)
{
     int saved;

     prfmsg(CHRTKO);
     VDP(chan)->stunned=(int)random_between(1L,8L);
     VDP(chan)->temper=0;
     output(chan);
     saved=usrnum;
     curusr(chan);
     prfmsg(ATTTKOO);
     tell_others_prompt(VDP(chan)->room);
     curusr(saved);
}

/* Check whether the player can be seen. */
int is_visible(int chan)
{
     if (VDP(chan)->invis < 1) {
          return(1);
     }
     return(0);
}

/* The higher, the likelier a monster goes for this player. */
int target_score(int chan)
{
     if (!is_playing(chan)) {
          return(-999);
     }
     else {
          return(VDP(chan)->temper-(int)random_between(1L,VDP(chan)->chr));
     }
}

/* Check the player's room membership. */
int in_room(int chan,long number)
{
     if (is_playing(chan) && VDP(chan)->room == number) {
          return(1);
     }
     return(0);
}

/* In the game and at the game prompt. */
int is_playing(int chan)
{
#ifdef GCWINNT
     if (in_game(chan) && usroff(chan)->substt == GAMPRM) {
#else
     if (in_game(chan) && user[chan].substt == GAMPRM) {
#endif
          return(1);
     }
     return(0);
}

/* Test whether the user is in the game. */
int in_game(int chan)
{
#ifdef GCWINNT
     if (chan >= 0 && nterms > chan && usroff(chan)->state == chrstt) {
#else
     if (chan >= 0 && nterms > chan && user[chan].state == chrstt) {
#endif
          return(1);
     }
     return(0);
}

/* Provoke the selected opponent. */
void provoke(int chan)
{
     if (VDP(chan)->temper < 5) {
          VDP(chan)->temper=5;
     }
     else if (VDP(chan)->temper < 10) {
          VDP(chan)->temper++;
     }
}

/* Advance the recovery from blindness. */
void blindness_fades(int chan)
{
     if (VDP(chan)->blind != 0) {
          VDP(chan)->blind--;
          if (!VDP(chan)->blind) {
               prfmsg(NOTBLI);
               output(chan);
          }
     }
}

/* Advance the recovery from deafness. */
void deafness_fades(int chan)
{
     if (VDP(chan)->deaf != 0) {
          VDP(chan)->deaf--;
          if (!VDP(chan)->deaf) {
               prfmsg(NOTDEF);
               output(chan);
          }
     }
}

/* Restore energy during a recovery tick. */
void recover_energy(int chan)
{
     VDP(chan)->energy+=VDP(chan)->agi;
     if (VDP(chan)->energy > (VDP(chan)->agi*5)) {
          VDP(chan)->energy=VDP(chan)->agi*5;
     }
}

/* Apply the slower recovery rate. */
void recover_slowly(int chan)
{
     VDP(chan)->energy+=(VDP(chan)->agi/4);
     if (VDP(chan)->energy > (VDP(chan)->agi*5)) {
          VDP(chan)->energy=VDP(chan)->agi*5;
     }
}

/* Restore hit points during a recovery tick. */
void recover_health(int chan)
{
     VDP(chan)->hp+=((int)random_between(1L,VDP(chan)->con)/10)+1;
     if (VDP(chan)->hp > VDP(chan)->maxhp) {
          VDP(chan)->hp=VDP(chan)->maxhp;
     }
}

/* Check for poison in the current room. */
void poisoned_room(int chan)
{
     VDP(chan)->hp-=numopt(LCPOISDM,5,500);
     if (VDP(chan)->hp < 0) {
          kill_player(chan);
     }
}

/* Apply damage from poison. */
int poison_hurts(int chan)
{
     if (VDP(chan)->flags&P_POISONED) {
          if (random_between(1L,VDP(chan)->con) < 8) {
               VDP(chan)->hp--;
               prfmsg(PSNING);
               output(chan);
          }
          return(1);
     }
     else {
          return(0);
     }
}

/* Consume food for the character. */
int eat(int chan)
{
     if (VDP(chan)->food) {
          VDP(chan)->food--;
          return(1);
     }
     else {
          VDP(chan)->hp--;
          prfmsg(STARVED);
          output(chan);
          poison_hurts(chan);
          return(0);
     }
}

/* Advance the invisibility timer. */
void invisibility_fades(int chan)
{
     if (VDP(chan)->invis != 0) {
          VDP(chan)->invis--;
          if (!VDP(chan)->invis) {
               prfmsg(YOUVIS);
               output(chan);
          }
     }
}

/* Reduce the character's anger. */
void calm_down(int chan)
{
     if (VDP(chan)->temper != 0) {
          VDP(chan)->temper--;
     }
}

/* Increase the character's anger. */
void grow_angry(int chan)
{
     if (VDP(chan)->temper < 255) {
          VDP(chan)->temper++;
     }
}

/* Only a player who is conscious sees it. */
void output_awake(int chan)
{
     if (!VDP(chan)->stunned) {
          output(chan);
     }
}

/* Recalculate the player's armor. */
void update_armor(void)
{
     int part;  /* Part */

     part=0;
     VDA->armor=VDA->agi;
     while (part < 10) {
          setbtv(gamebb);
          if (!acqbtv(&item,spr("I%5s",spr("%d",worn_item(part))),0)) {
               VDA->off[part]=VDA->def[part]=0;
               rstbtv();
          }
          else {
               VDA->armor+=VDA->def[part];
          }
          part++;
     }
}

/* Recalculate armor for the specified player. */
void update_armor_of(int chan)
{
     int part;  /* Part */

     part=0;
     VDP(chan)->armor=VDP(chan)->agi;
     while (part < 10) {
          setbtv(gamebb);
          if (!acqbtv(&item,spr("I%5s",spr("%d",worn_item_of(part,chan))),0)) {
               VDP(chan)->off[part]=VDP(chan)->def[part]=0;
               rstbtv();
          }
          else {
               VDP(chan)->armor+=VDP(chan)->def[part];
          }
          part++;
     }
}

/* Advance the recovery from dizziness. */
void dizziness_fades(int chan)
{
     if (VDP(chan)->flags&P_DIZZY) {
          if ((int)random_between(1L,100L) > VDP(chan)->intel) {
               prfmsg(YOUSTDIZ);
               output(chan);
          }
          else {
               prfmsg(YOUNODIZ);
               output(chan);
               VDP(chan)->flags&=~P_DIZZY;
          }
     }
}

/* Check for a stunned character. */
int is_stunned(int chan)
{
     if (VDP(chan)->stunned != 0) {
          return(1);
     }
     return(0);
}

/* Check whether the player is near death. */
int is_dying(int chan)
{
     if (VDP(chan)->hp < (VDP(chan)->maxhp/10) || VDP(chan)->hp < 10) {
          return(1);
     }
     return(0);
}

/* Return the character to an awake state. */
void wake_up(int chan)
{
     if (is_stunned(chan)) {
          VDP(chan)->stunned--;
          if (!is_stunned(chan)) {
               prfmsg(AWAKEN);
          }
          else {
               prfmsg(AREUNC,spr("%d",VDP(chan)->stunned*15));
          }
          output(chan);
     }
}

/* Enough experience for the next level? */
void gain_level(void)
{
     int i;
     int attribute;  /* Attribute */

     if (((((long)(VDA->level+1)*VDA->level)*250)+((VDA->level*(VDA->level-1))*250)) <= VDA->exp) {
          if (VDA->level < 255) {
               prfmsg(NEWLVL,VDA->level+=1);
          }
          else {
               prfmsg(NEWLVL,255);
          }
          attribute=random_between(1L,8L);
          switch (attribute) {
          case 1:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->str+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Strength",VDA->str);
               break;
          case 2:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->agi+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Agility",VDA->agi);
               break;
          case 3:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->intel+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Intelligence",VDA->intel);
               break;
          case 4:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->wis+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Wisdom",VDA->wis);
               break;
          case 5:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->chr+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Charisma",VDA->chr);
               break;
          case 6:
               VDA->maxhp+=(int)random_between(1L,6L);
               VDA->con+=(int)random_between(1L,4L);
               prfmsg(ATRINC,"Constitution",VDA->con);
               break;
          case 7:
               for (i=0 ; i < 3 ; i++) {
                    VDA->maxhp+=(int)random_between(1L,6L);
               }
          }
          prfmsg(ATRINC,"Maximum Health",VDA->maxhp);
          save_player();
          output(usrnum);
          clrprf();
     }
}

/* Charge the player for an attribute increase. */
int buy_attribute(void)
{
     long price;  /* Quoted price */

     if (sameas(margv[1],"str")) {
          if (VDA->str > 99) {
               prfmsg(ATRLIMR,"Strength");
          }
          else if (raise_attribute(&VDA->str,&price)) {
               prfmsg(ATRUPD,"Strength",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Strength",spr("%ld",price));
          }
          return(1);
     }
     else if (sameas(margv[1],"agi")) {
          if (VDA->agi > 99) {
               prfmsg(ATRLIMR,"Agility");
          }
          else if (raise_attribute(&VDA->agi,&price)) {
               prfmsg(ATRUPD,"Agility",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Agility",spr("%ld",price));
          }
          return(1);
     }
     else if (sameas(margv[1],"con")) {
          if (VDA->con > 99) {
               prfmsg(ATRLIMR,"Constitution");
          }
          else if (raise_attribute(&VDA->con,&price)) {
               prfmsg(ATRUPD,"Constitution",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Constitution",spr("%ld",price));
          }
          return(1);
     }
     else if (sameas(margv[1],"int")) {
          if (VDA->intel > 99) {
               prfmsg(ATRLIMR,"Intel");
          }
          else if (raise_attribute(&VDA->intel,&price)) {
               prfmsg(ATRUPD,"Intel",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Intel",spr("%ld",price));
          }
          return(1);
     }
     else if (sameas(margv[1],"wis")) {
          if (VDA->wis > 99) {
               prfmsg(ATRLIMR,"Wisdom");
          }
          else if (raise_attribute(&VDA->wis,&price)) {
               prfmsg(ATRUPD,"Wisdom",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Wisdom",spr("%ld",price));
          }
          return(1);
     }
     else if (sameas(margv[1],"chr")) {
          if (VDA->chr > 99) {
               prfmsg(ATRLIMR,"Charisma");
          }
          else if (raise_attribute(&VDA->chr,&price)) {
               prfmsg(ATRUPD,"Charisma",spr("%ld",price));
          }
          else {
               prfmsg(ATGLDN,"Charisma",spr("%ld",price));
          }
          return(1);
     }
     else {
          return(0);
     }
}

/* Increase the requested attribute. */
int raise_attribute(char *attribute,long *price)
{
     long value;  /* Numeric value being processed */

     value=(long)*attribute;
     if ((*price=value*value*200/(long)VDA->level) <= VDA->gold) {
          VDA->gold-=*price;
          (*attribute)++;
          save_player();
          return(1);
     }
     return(0);
}

/* Roll the attributes of a new character. */
void roll_character(void)
{
     int i;

     VDA->flags^=P_VERBOSE;
     VDA->room=numopt(SPLTYP23+VDA->race,1,32000);
     VDA->str=0;
     VDA->agi=0;
     VDA->intel=0;
     VDA->chr=0;
     VDA->wis=0;
     VDA->con=0;
     VDA->exp=0;
     VDA->level=1;
     VDA->height=0;
     VDA->weight=0;
     VDA->platinum=platstar;
     VDA->gold=goldstar;
     VDA->maxhp=0;
     VDA->hp=0;
     VDA->prompt=0;
     for (i=0 ; i < 5 ; i++) {
          VDA->str+=(int)random_between(1L,6L);
          VDA->agi+=(int)random_between(1L,6L);
          VDA->intel+=(int)random_between(1L,6L);
          VDA->chr+=(int)random_between(1L,6L);
          VDA->wis+=(int)random_between(1L,6L);
          VDA->con+=(int)random_between(1L,6L);
          VDA->height+=(int)random_between(12L,17L);
          VDA->weight+=(int)random_between(1L,3L);
          VDA->hp+=(int)random_between(1L,((hlthst/5)+1));
     }
     VDA->maxhp=VDA->hp;
     VDA->str=(numopt(RACSTR1+(VDA->race-1)*8,-9,9)+numopt(CLSSTR1+(VDA->class-1)*6,-9,9))+VDA->str;
     VDA->agi=(numopt(RACAGI1+(VDA->race-1)*8,-9,9)+numopt(CLSAGI1+(VDA->class-1)*6,-9,9))+VDA->agi;
     VDA->intel=(numopt(RACINT1+(VDA->race-1)*8,-9,9)+numopt(CLSINT1+(VDA->class-1)*6,-9,9))+VDA->intel;
     VDA->wis=(numopt(RACWIS1+(VDA->race-1)*8,-9,9)+numopt(CLSWIS1+(VDA->class-1)*6,-9,9))+VDA->wis;
     VDA->chr=(numopt(RACCHR1+(VDA->race-1)*8,-9,9)+numopt(CLSCHR1+(VDA->class-1)*6,-9,9))+VDA->chr;
     VDA->con=(numopt(RACCON1+(VDA->race-1)*8,-9,9)+numopt(CLSCON1+(VDA->class-1)*6,-9,9))+VDA->con;
     VDA->weight+=numopt(RACWGT1+(VDA->race-1)*8,-20,20);
     VDA->height+=numopt(RACHGT1+(VDA->race-1)*8,-45,20);
     /* the sex is stored as a capital, so everyone gets the last pair */
     if (VDA->sex == 'f') {
          VDA->agi+=2;
          VDA->chr+=2;
     }
     else if (VDA->sex == 'm') {
          VDA->str+=2;
          VDA->intel+=2;
     }
     else {
          VDA->wis+=2;
          VDA->con+=2;
     }
     VDA->weight+=VDA->height;
     if (VDA->str < numopt(MINSTR,1,20)) {
          VDA->str=numopt(MINSTR,1,20);
     }
     if (VDA->agi < numopt(MINAGI,1,20)) {
          VDA->agi=numopt(MINAGI,1,20);
     }
     if (VDA->intel < numopt(MININT,1,20)) {
          VDA->intel=numopt(MININT,1,20);
     }
     if (VDA->wis < numopt(MINWIS,1,20)) {
          VDA->wis=numopt(MINWIS,1,20);
     }
     if (VDA->chr < numopt(MINCHR,1,20)) {
          VDA->chr=numopt(MINCHR,1,20);
     }
     if (VDA->con < numopt(MINCON,1,20)) {
          VDA->con=numopt(MINCON,1,20);
     }
     VDA->energy=VDA->agi*5;
     VDA->food=300;
     usrptr->substt=CHAAGN;
     prfmsg(CHASTAT7);
     prfmsg(CHAAGN);
}

/* Read the character from the player database. */
int load_player(void)
{
     int i;

     setbtv(plyrbb);
     if (acqbtv(&player,usaptr->userid,0)) {
          setmem(vdaptr,sizeof(struct chrvda),0);
          VDA->room=player.room;
          VDA->body[0]=player.body[0];
          VDA->body[1]=player.body[1];
          VDA->body[2]=player.body[2];
          VDA->body[3]=player.body[3];
          VDA->body[4]=player.body[4];
          VDA->body[5]=player.body[5];
          VDA->body[6]=player.body[6];
          VDA->body[7]=player.body[7];
          VDA->body[8]=player.body[8];
          VDA->body[9]=player.body[9];
          VDA->flags=player.flags;
          VDA->race=player.race;
          VDA->class=player.class;
          VDA->sex=player.sex;
          VDA->height=player.height;
          VDA->weight=player.weight;
          VDA->str=player.str;
          VDA->agi=player.agi;
          VDA->intel=player.intel;
          VDA->chr=player.chr;
          VDA->wis=player.wis;
          VDA->con=player.con;
          VDA->level=player.level;
          VDA->exp=player.exp;
          VDA->platinum=player.platinum;
          VDA->deaths=player.deaths;
          VDA->gold=player.gold;
          VDA->food=player.food;
          VDA->energy=player.energy;
          VDA->maxhp=player.maxhp;
          VDA->hp=player.hp;
          VDA->prompt=player.prompt;
          for (i=0 ; i < 10 ; i++) {
               VDA->off[i]=player.off[i];
               VDA->def[i]=player.def[i];
               VDA->wgt[i]=player.wgt[i];
               VDA->eng[i]=player.eng[i];
               VDA->breaks[i]=player.breaks[i];
               VDA->armor+=player.def[i];
          }
          for (i=0 ; i < 20 ; i++) {
               VDA->sack[i]=player.sack[i];
          }
          strcpy(VDA->name,player.name);
          rstbtv();
          return(1);
     }
     else {
          rstbtv();
          return(0);
     }
}

/* Write the character back to the player database. */
void save_player(void)
{
     int i;

     setbtv(plyrbb);
     setmem(&player,sizeof(player),0);
     acqbtv(&player,usaptr->userid,0);
     player.race=VDA->race;
     player.class=VDA->class;
     player.sex=VDA->sex;
     player.height=VDA->height;
     player.weight=VDA->weight;
     player.str=VDA->str;
     player.agi=VDA->agi;
     player.intel=VDA->intel;
     player.chr=VDA->chr;
     player.wis=VDA->wis;
     player.con=VDA->con;
     player.platinum=VDA->platinum;
     player.gold=VDA->gold;
     player.food=VDA->food;
     player.energy=VDA->energy;
     player.hp=VDA->hp;
     player.maxhp=VDA->maxhp;
     player.deaths=VDA->deaths;
     strcpy(player.name,VDA->name);
     player.room=0;
     player.room=VDA->room;
     if (acqbtv(NULL,usaptr->userid,0)) {
          player.body[0]=VDA->body[0];
          player.body[1]=VDA->body[1];
          player.body[2]=VDA->body[2];
          player.body[3]=VDA->body[3];
          player.body[4]=VDA->body[4];
          player.body[5]=VDA->body[5];
          player.body[6]=VDA->body[6];
          player.body[7]=VDA->body[7];
          player.body[8]=VDA->body[8];
          player.body[9]=VDA->body[9];
          player.flags=VDA->flags;
          player.level=VDA->level;
          player.exp=VDA->exp;
          player.prompt=VDA->prompt;
          for (i=0 ; i < 10 ; i++) {
               player.off[i]=VDA->off[i];
               player.def[i]=VDA->def[i];
               player.wgt[i]=VDA->wgt[i];
               player.eng[i]=VDA->eng[i];
               player.breaks[i]=VDA->breaks[i];
          }
          for (i=0 ; i < 20 ; i++) {
               player.sack[i]=VDA->sack[i];
          }
          strcpy(player.name,VDA->name);
          updbtv(&player);
     }
     else {
          strcpy(player.userid,usaptr->userid);
          player.room=numopt(SPLTYP23+VDA->race,1,32000);
          player.level=1;
          insbtv(&player);
     }
     save_score();
}

/* Calculate the character's carrying capacity. */
int weight_limit(void)
{
     return(((VDA->str*VDA->str)/4));
}
