/* Text variables: what the messages show about the player, the room and the records. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

long racemask=0;                   /* the races and classes shown as chosen in a list */
long clsmask=0;
char racecnt=0;                    /* next one of the list to show */
char clscnt=0;

void register_textvars(void)
{
     register_textvar("LC_HP",tv_hp);
     register_textvar("LC_CLASS",tv_class);
     register_textvar("LC_RACE",tv_race);
     register_textvar("LC_PLYR",tv_plyr);
     register_textvar("LC_SEX",tv_sex);
     register_textvar("LC_HEIGHT",tv_height);
     register_textvar("LC_WEIGHT",tv_weight);
     register_textvar("LC_MAXHP",tv_maxhp);
     register_textvar("LC_LVL",tv_lvl);
     register_textvar("LC_EXPER",tv_exper);
     register_textvar("LC_EXPNEXT",tv_expnext);
     register_textvar("LC_INVIS",tv_invis);
     register_textvar("LC_POIS",tv_pois);
     register_textvar("LC_AC",tv_ac);
     register_textvar("LC_STR",tv_str);
     register_textvar("LC_AGI",tv_agi);
     register_textvar("LC_INT",tv_int);
     register_textvar("LC_WIS",tv_wis);
     register_textvar("LC_CHR",tv_chr);
     register_textvar("LC_CON",tv_con);
     register_textvar("LC_ENERGY",tv_energy);
     register_textvar("LC_MAXENERGY",tv_maxenergy);
     register_textvar("LC_GOLD",tv_gold);
     register_textvar("LC_PLATINUM",tv_platinum);
     register_textvar("LC_FOOD",tv_food);
     register_textvar("LC_ENCUM",tv_encum);
     register_textvar("LC_MAXEN",tv_maxen);
     register_textvar("LC_INIT_CLASS",tv_init_class);
     register_textvar("LC_COLOR_CLS",tv_color_cls);
     register_textvar("LC_LIST_RAC",tv_list_rac);
     register_textvar("LC_INIT_RACE",tv_init_race);
     register_textvar("LC_COLOR_RAC",tv_color_rac);
     register_textvar("LC_LIST_CLS",tv_list_cls);
     register_textvar("LC_LISTCLASS",tv_listclass);
     register_textvar("LC_LISTRACE",tv_listrace);
     register_textvar("LC_CURDIR",tv_curdir);
     register_textvar("LC_UBODY",tv_ubody);
     register_textvar("LC_LBODY",tv_lbody);
     register_textvar("LC_LFHAND",tv_lfhand);
     register_textvar("LC_RTHAND",tv_rthand);
     register_textvar("LC_HEAD",tv_head);
     register_textvar("LC_NECK",tv_neck);
     register_textvar("LC_FEET",tv_feet);
     register_textvar("LC_LFARM",tv_lfarm);
     register_textvar("LC_RTARM",tv_rtarm);
     register_textvar("LC_HANDS",tv_hands);
     register_textvar("LC_INV1",tv_inv1);
     register_textvar("LC_INV2",tv_inv2);
     register_textvar("LC_INV3",tv_inv3);
     register_textvar("LC_INV4",tv_inv4);
     register_textvar("LC_INV5",tv_inv5);
     register_textvar("LC_INV6",tv_inv6);
     register_textvar("LC_INV7",tv_inv7);
     register_textvar("LC_INV8",tv_inv8);
     register_textvar("LC_INV9",tv_inv9);
     register_textvar("LC_INV10",tv_inv10);
     register_textvar("LC_INV11",tv_inv11);
     register_textvar("LC_INV12",tv_inv12);
     register_textvar("LC_INV13",tv_inv13);
     register_textvar("LC_INV14",tv_inv14);
     register_textvar("LC_INV15",tv_inv15);
     register_textvar("LC_INV16",tv_inv16);
     register_textvar("LC_INV17",tv_inv17);
     register_textvar("LC_INV18",tv_inv18);
     register_textvar("LC_INV19",tv_inv19);
     register_textvar("LC_INV20",tv_inv20);
     register_textvar("LC_HLPROOM",tv_hlproom);
     register_textvar("LC_HLPTYPE",tv_hlptype);
     register_textvar("LC_HLPTOPIC",tv_hlptopic);
     register_textvar("LC_HLPLVL",tv_hlplvl);
     register_textvar("LC_RNAME",tv_rname);
     register_textvar("LC_RNUM",tv_rnum);
     register_textvar("LC_RCLS",tv_rcls);
     register_textvar("LC_RDESC",tv_rdesc);
     register_textvar("LC_RGOLD",tv_rgold);
     register_textvar("LC_RFOOD",tv_rfood);
     register_textvar("OTHUSN",tv_othusn);
     register_textvar("LC_OTHPLYRNAME",tv_othplyrname);
     register_textvar("LC_NOFITEROOM",tv_nofiteroom);
     register_textvar("LC_TRAPROOM",tv_traproom);
     register_textvar("LC_POISONROOM",tv_poisonroom);
     register_textvar("LC_HEALROOM",tv_healroom);
     register_textvar("LC_DARKROOM",tv_darkroom);
     register_textvar("LC_SILENTROOM",tv_silentroom);
     register_textvar("LC_SLEEPYROOM",tv_sleepyroom);
     register_textvar("LC_LOCKERROOM",tv_lockerroom);
     register_textvar("EXN_LC",tv_exn);
     register_textvar("EXS_LC",tv_exs);
     register_textvar("EXE_LC",tv_exe);
     register_textvar("EXW_LC",tv_exw);
     register_textvar("EXNE_LC",tv_exne);
     register_textvar("EXNW_LC",tv_exnw);
     register_textvar("EXSE_LC",tv_exse);
     register_textvar("EXSW_LC",tv_exsw);
     register_textvar("EXA_LC",tv_exa);
     register_textvar("EXB_LC",tv_exb);
     register_textvar("LC_OTHHP",tv_othhp);
     register_textvar("LC_OTHMAXHP",tv_othmaxhp);
     register_textvar("LC_OTHENERGY",tv_othenergy);
     register_textvar("LC_OTHMAXENERGY",tv_othmaxenergy);
     register_textvar("LC_OTHFOOD",tv_othfood);
     register_textvar("LC_FOODBAR",tv_foodbar);
     register_textvar("LC_HEALBAR",tv_healbar);
     register_textvar("LC_ENERBAR",tv_enerbar);
     register_textvar("LC_SPLITM1",tv_splitm1);
     register_textvar("LC_SPLITM2",tv_splitm2);
     register_textvar("LC_SPLITM3",tv_splitm3);
     register_textvar("LC_SPLITM4",tv_splitm4);
     register_textvar("LC_SPLITM5",tv_splitm5);
     register_textvar("LC_SPLITM6",tv_splitm6);
     register_textvar("LC_SPLITM7",tv_splitm7);
     register_textvar("LC_SPLITM8",tv_splitm8);
     register_textvar("LC_SPLITM1U",tv_splitm1u);
     register_textvar("LC_SPLITM2U",tv_splitm2u);
     register_textvar("LC_SPLITM3U",tv_splitm3u);
     register_textvar("LC_SPLITM4U",tv_splitm4u);
     register_textvar("LC_SPLITM5U",tv_splitm5u);
     register_textvar("LC_SPLITM6U",tv_splitm6u);
     register_textvar("LC_SPLITM7U",tv_splitm7u);
     register_textvar("LC_SPLITM8U",tv_splitm8u);
     register_textvar("LC_SPLNAME",tv_splname);
     register_textvar("LC_SPLLVL",tv_spllvl);
     register_textvar("LC_SPLMP",tv_splmp);
     register_textvar("LC_SPLRNG",tv_splrng);
     register_textvar("LC_SPLPOT",tv_splpot);
}

char *tv_hp(void)
{
     return(spr("%d",VDA->hp));
}

char *tv_class(void)
{
     return(classes[VDA->class]);
}

char *tv_race(void)
{
     return(races[VDA->race]);
}

char *tv_init_class(void)
{
     clscnt=0;
     return("");
}

char *tv_color_cls(void)
{
     if (clscnt > 0 && clscnt < 17) {
          clscnt+=8;
     }
     else if (clscnt >= 17) {
          clscnt-=15;
     }
     else {
          clscnt++;
     }
     if (clsmask&(1L<<(clscnt-1))) {
          return("\33[1;44m");
     }
     else {
          return("\33[0;44m");
     }
}

char *tv_list_cls(void)
{
     if (clscnt > 0 && clscnt < 17) {
          clscnt+=8;
     }
     else {
          if (clscnt >= 17) {
               clscnt+=241;
               return("");
          }
          clscnt++;
     }
     return("");
}

char *tv_init_race(void)
{
     racecnt=0;
     return("");
}

char *tv_color_rac(void)
{
     if (racecnt > 0 && racecnt < 17) {
          racecnt+=8;
     }
     else if (racecnt >= 17) {
          racecnt-=15;
     }
     else {
          racecnt++;
     }
     if (racemask&(1L<<(racecnt-1))) {
          return("\33[1;44m");
     }
     else {
          return("\33[0;44m");
     }
}

char *tv_list_rac(void)
{
     if (racecnt > 0 && racecnt < 17) {
          racecnt+=8;
     }
     else {
          if (racecnt >= 17) {
               racecnt+=241;
               return("");
          }
          racecnt++;
     }
     return("");
}

char *tv_listclass(void)
{
     return(classes[clscnt]);
}

char *tv_listrace(void)
{
     return(races[racecnt]);
}

char *tv_curdir(void)
{
     return(dirstg[VDA->dir]);
}

char *tv_plyr(void)
{
     setbtv(plyrbb);
     if (usrptr->substt == CHAAGN) {
          return(VDA->name);
     }
     else {
          if (usrptr->substt == PYRCLA) {
               return(VDA->name);
          }
          if (acqbtv(&player,usaptr->userid,0)) {
               return(player.name);
          }
          else {
               return(usaptr->userid);
          }
     }
}

char *tv_sex(void)
{
     switch (VDA->sex) {
     case 'M':
          return("Male");
     case 'F':
          return("Female");
     default:
          return("Other");
     }
}

char *tv_height(void)
{
     return(spr("%d",VDA->height));
}

char *tv_weight(void)
{
     return(spr("%d",VDA->weight));
}

char *tv_maxhp(void)
{
     return(spr("%d",VDA->maxhp));
}

char *tv_lvl(void)
{
     return(spr("%d",VDA->level));
}

char *tv_exper(void)
{
     return(spr("%ld",VDA->exp));
}

char *tv_invis(void)
{
     if (VDA->invis != 0) {
          return("Invisible");
     }
     else {
          return("Visible");
     }
}

char *tv_pois(void)
{
     if (VDA->flags&P_POISONED) {
          return("Poisoned");
     }
     else {
          return("Healthy");
     }
}

char *tv_ac(void)
{
     return(spr("%d",VDA->armor));
}

char *tv_str(void)
{
     return(spr("%d",VDA->str));
}

char *tv_agi(void)
{
     return(spr("%d",VDA->agi));
}

char *tv_int(void)
{
     return(spr("%d",VDA->intel));
}

char *tv_wis(void)
{
     return(spr("%d",VDA->wis));
}

char *tv_chr(void)
{
     return(spr("%d",VDA->chr));
}

char *tv_con(void)
{
     return(spr("%d",VDA->con));
}

char *tv_energy(void)
{
     return(spr("%d",VDA->energy));
}

char *tv_maxenergy(void)
{
     return(spr("%d",VDA->agi*5));
}

char *tv_gold(void)
{
     return(spr("%ld",VDA->gold));
}

char *tv_platinum(void)
{
     return(spr("%ld",VDA->platinum));
}

char *tv_food(void)
{
     return(spr("%ld",VDA->food));
}

char *tv_encum(void)
{
     return(spr("%d",weight_carried()));
}

char *tv_maxen(void)
{
     return(spr("%d",weight_limit()));
}

char *tv_expnext(void)
{
     long needed;

     needed=((VDA->level+1)*VDA->level)*250+(VDA->level*(VDA->level-1))*250;
     return(l2as(needed));
}

char *tv_ubody(void)
{
     return(worn_text(VDA->body[0]));
}

char *tv_lbody(void)
{
     return(worn_text(VDA->body[1]));
}

char *tv_lfhand(void)
{
     return(worn_text(VDA->body[2]));
}

char *tv_rthand(void)
{
     return(worn_text(VDA->body[3]));
}

char *tv_head(void)
{
     return(worn_text(VDA->body[4]));
}

char *tv_neck(void)
{
     return(worn_text(VDA->body[5]));
}

char *tv_feet(void)
{
     return(worn_text(VDA->body[6]));
}

char *tv_lfarm(void)
{
     return(worn_text(VDA->body[7]));
}

char *tv_rtarm(void)
{
     return(worn_text(VDA->body[8]));
}

char *tv_hands(void)
{
     return(worn_text(VDA->body[9]));
}

char *worn_text(int number)
{
     setbtv(gamebb);
     if (acqbtv(&item,spr("I%5s",spr("%d",number)),0)) {
          rstbtv();
     }
     else {
          rstbtv();
          return("Nothing");
     }
     return(item.name);
}

char *tv_inv1(void)
{
     return(sack_text(VDA->sack[0]));
}

char *tv_inv2(void)
{
     return(sack_text(VDA->sack[1]));
}

char *tv_inv3(void)
{
     return(sack_text(VDA->sack[2]));
}

char *tv_inv4(void)
{
     return(sack_text(VDA->sack[3]));
}

char *tv_inv5(void)
{
     return(sack_text(VDA->sack[4]));
}

char *tv_inv6(void)
{
     return(sack_text(VDA->sack[5]));
}

char *tv_inv7(void)
{
     return(sack_text(VDA->sack[6]));
}

char *tv_inv8(void)
{
     return(sack_text(VDA->sack[7]));
}

char *tv_inv9(void)
{
     return(sack_text(VDA->sack[8]));
}

char *tv_inv10(void)
{
     return(sack_text(VDA->sack[9]));
}

char *tv_inv11(void)
{
     return(sack_text(VDA->sack[10]));
}

char *tv_inv12(void)
{
     return(sack_text(VDA->sack[11]));
}

char *tv_inv13(void)
{
     return(sack_text(VDA->sack[12]));
}

char *tv_inv14(void)
{
     return(sack_text(VDA->sack[13]));
}

char *tv_inv15(void)
{
     return(sack_text(VDA->sack[14]));
}

char *tv_inv16(void)
{
     return(sack_text(VDA->sack[15]));
}

char *tv_inv17(void)
{
     return(sack_text(VDA->sack[16]));
}

char *tv_inv18(void)
{
     return(sack_text(VDA->sack[17]));
}

char *tv_inv19(void)
{
     return(sack_text(VDA->sack[18]));
}

char *tv_inv20(void)
{
     return(sack_text(VDA->sack[19]));
}

char *sack_text(int number)
{
     setbtv(gamebb);
     if (acqbtv(&item,spr("I%5s",spr("%d",number)),0)) {
          rstbtv();
          return(item.name);
     }
     else {
          rstbtv();
          return("Empty Space");
     }
}

char *tv_hlproom(void)
{
     if (HLPV->room < 1) {
          return("All Rooms");
     }
     else {
          return(spr("%ld",help.room));
     }
}

char *tv_hlptype(void)
{
     switch (help.type) {
     case 1:
          return("Help <keyword>");
     case 2:
          return("Look <keyword>");
     default:
          return("<keyword>");
     }
}

char *tv_hlptopic(void)
{
     return(&help.key[30]);
}

char *tv_hlplvl(void)
{
     return(spr("%d",help.level));
}

char *tv_rname(void)
{
     return(room.name);
}

char *tv_rnum(void)
{
     return(spr("%ld",room.number));
}

char *tv_rcls(void)
{
     return(spr("%d",room.class));
}

char *tv_rdesc(void)
{
     setbtv(helpbb);
     if (acqbtv(&help,spr("%ld:detail",room.number),0) && VDA->level >= help.level && (help.races&(long)(1<<VDA->race)) && (help.classes&(long)(1<<VDA->class))) {
          rstbtv();
          return(help.text);
     }
     else {
          rstbtv();
          return(room.desc);
     }
}

char *tv_rgold(void)
{
     if (room.gold) {
          return(spr("%d Gold  ",room.gold));
     }
     else {
          return("");
     }
}

char *tv_rfood(void)
{
     if (room.food) {
          return(spr("%d Food",room.food));
     }
     else {
          return("");
     }
}

char *tv_othusn(void)
{
     return(spr("%d",othusn));
}

char *tv_othplyrname(void)
{
     return(VDP(othusn)->name);
}

char *tv_nofiteroom(void)
{
     if (VDA->rmflags&RM_PEACE) {
          return("No Combat");
     }
     else {
          return("Combat Allowed");
     }
}

char *tv_traproom(void)
{
     if (VDA->rmflags&RM_TRAP) {
          return("Room Booby Trapped");
     }
     else {
          return("Room may be safely entered");
     }
}

char *tv_poisonroom(void)
{
     if (VDA->rmflags&RM_POISON) {
          return("Room is poisoned");
     }
     else {
          return("Room is not poisoned");
     }
}

char *tv_healroom(void)
{
     if (VDA->rmflags&RM_HEALING) {
          return("Room is healing room");
     }
     else {
          return("Room is not healing room");
     }
}

char *tv_darkroom(void)
{
     if (VDA->rmflags&RM_DARK) {
          return("Room is dark");
     }
     else {
          return("Room is light");
     }
}

char *tv_silentroom(void)
{
     if (VDA->rmflags&RM_SILENT) {
          return("Room is silent");
     }
     else {
          return("Room conducts sound");
     }
}

char *tv_sleepyroom(void)
{
     if (VDA->rmflags&RM_TIRING) {
          return("Room tires players");
     }
     else {
          return("Room does not tire players");
     }
}

char *tv_lockerroom(void)
{
     if (VDA->rmflags&RM_LOCKERS) {
          return("Room contains lockers");
     }
     else {
          return("Room does not contain lockers");
     }
}

char *tv_exn(void)
{
     if (!VDA->exits[0]) {
          return("══════");
     }
     else if (VDA->exitflg&HIDDEN(0)) {
          return(spr("%s",center_hidden(VDA->exits[0])));
     }
     else {
          return(center_number(VDA->exits[0]));
     }
}

char *tv_exs(void)
{
     if (!VDA->exits[1]) {
          return("══════");
     }
     else if (VDA->exitflg&HIDDEN(1)) {
          return(spr("%s",center_hidden(VDA->exits[1])));
     }
     else {
          return(center_number(VDA->exits[1]));
     }
}

char *tv_exe(void)
{
     if (!VDA->exits[2]) {
          return("   ║  ");
     }
     else if (VDA->exitflg&HIDDEN(2)) {
          return(spr("%s",center_hidden(VDA->exits[2])));
     }
     else {
          return(center_number(VDA->exits[2]));
     }
}

char *tv_exw(void)
{
     if (!VDA->exits[3]) {
          return("   ║  ");
     }
     else if (VDA->exitflg&HIDDEN(3)) {
          return(spr("%s",center_hidden(VDA->exits[3])));
     }
     else {
          return(center_number(VDA->exits[3]));
     }
}

char *tv_exne(void)
{
     if (!VDA->diags[0]) {
          return("═══╗  ");
     }
     else if (VDA->exitflg&HIDDEN(6)) {
          return(spr("%s",center_hidden(VDA->diags[0])));
     }
     else {
          return(center_number(VDA->diags[0]));
     }
}

char *tv_exnw(void)
{
     if (!VDA->diags[1]) {
          return("   ╔══");
     }
     else if (VDA->exitflg&HIDDEN(7)) {
          return(spr("%s",center_hidden(VDA->diags[1])));
     }
     else {
          return(center_number(VDA->diags[1]));
     }
}

char *tv_exse(void)
{
     if (!VDA->diags[2]) {
          return("═══╝  ");
     }
     else if (VDA->exitflg&HIDDEN(8)) {
          return(spr("%s",center_hidden(VDA->diags[2])));
     }
     else {
          return(center_number(VDA->diags[2]));
     }
}

char *tv_exsw(void)
{
     if (!VDA->diags[3]) {
          return("   ╚══");
     }
     else if (VDA->exitflg&HIDDEN(9)) {
          return(spr("%s",center_hidden(VDA->diags[3])));
     }
     else {
          return(center_number(VDA->diags[3]));
     }
}

char *tv_exa(void)
{
     if (!VDA->exits[4]) {
          return(" NONE ");
     }
     else if (VDA->exitflg&HIDDEN(4)) {
          return(spr("%s",center_hidden(VDA->exits[4])));
     }
     else {
          return(center_number(VDA->exits[4]));
     }
}

char *tv_exb(void)
{
     if (!VDA->exits[5]) {
          return(" NONE ");
     }
     else if (VDA->exitflg&HIDDEN(5)) {
          return(spr("%s",center_hidden(VDA->exits[5])));
     }
     else {
          return(center_number(VDA->exits[5]));
     }
}

char *tv_othhp(void)
{
     if (is_dying(othusn)) {
          return(spr("\33[31m%d",VDP(othusn)->hp));
     }
     else if (VDP(othusn)->hp < (VDP(othusn)->maxhp/2)) {
          return(spr("\33[33m%d",VDP(othusn)->hp));
     }
     else {
          return(spr("%d",VDP(othusn)->hp));
     }
}

char *tv_othmaxhp(void)
{
     return(spr("%d",VDP(othusn)->maxhp));
}

char *tv_othenergy(void)
{
     if (VDP(othusn)->energy < VDP(othusn)->agi) {
          return(spr("\33[31m%d",VDP(othusn)->energy));
     }
     else if (VDP(othusn)->energy < ((VDP(othusn)->agi*5)/2)) {
          return(spr("\33[33m%d",VDP(othusn)->energy));
     }
     else {
          return(spr("%d",VDP(othusn)->energy));
     }
}

char *tv_othmaxenergy(void)
{
     return(spr("%d",VDP(othusn)->agi*5));
}

char *tv_othfood(void)
{
     if (VDP(othusn)->food < 25) {
          return(spr("\33[31m%ld",VDP(othusn)->food));
     }
     else if (VDP(othusn)->food < 50) {
          return(spr("\33[33m%ld",VDP(othusn)->food));
     }
     else {
          return(spr("%ld",VDP(othusn)->food));
     }
}

char *tv_foodbar(void)
{
     char *bar;

     bar="     ";
     if (VDP(othusn)->food <= 10L) {
          return("     ");
     }
     switch (VDP(othusn)->food/100L) {
     case 0:
          strcpy(bar,"\33[31m█    ");
          break;
     case 1:
          strcpy(bar,"\33[33m██   ");
          break;
     case 2:
          strcpy(bar,"███  ");
          break;
     case 3:
          strcpy(bar,"████ ");
          break;
     case 4:
          strcpy(bar,"█████");
          break;
     default:
          strcpy(bar,"█████");
     }
     return(bar);
}

char *tv_healbar(void)
{
     if (is_dying(othusn)) {
          return(spr("\33[31m%s",bar(((VDP(othusn)->hp*100L)/VDP(othusn)->maxhp))));
     }
     else if (VDP(othusn)->hp < ((long)VDP(othusn)->maxhp/2)) {
          return(spr("\33[33m%s",bar(((VDP(othusn)->hp*100L)/VDP(othusn)->maxhp))));
     }
     else {
          return(bar(((VDP(othusn)->hp*100L)/VDP(othusn)->maxhp)));
     }
}

char *tv_enerbar(void)
{
     if (VDP(othusn)->energy < VDP(othusn)->agi) {
          return(spr("\33[31m%s",bar(VDP(othusn)->energy*100L/(VDP(othusn)->agi*5L))));
     }
     else if (VDP(othusn)->energy < VDP(othusn)->agi*5L/2) {
          return(spr("\33[33m%s",bar(VDP(othusn)->energy*100L/(VDP(othusn)->agi*5L))));
     }
     else {
          return(bar(VDP(othusn)->energy*100L/(VDP(othusn)->agi*5L)));
     }
}

/* A room number on the map, 6 wide. */
char *center_number(long number)
{
     int digits;

     digits=strlen(l2as(number));
     switch (digits) {
     case 1:
          return(spr("   %s  ",l2as(number)));
     case 2:
          return(spr("  %s  ",l2as(number)));
     case 3:
          return(spr("  %s ",l2as(number)));
     case 4:
          return(spr(" %s ",l2as(number)));
     case 5:
          return(spr(" %s",l2as(number)));
     case 6:
          return(spr("%s",l2as(number)));
     default:
          return("Error!");
     }
}

/* The same in reverse video, for a hidden exit. */
char *center_hidden(long number)
{
     int digits;

     digits=strlen(l2as(number));
     switch (digits) {
     case 1:
          return(spr("   \33[30;47m%s\33[37;40m  ",l2as(number)));
     case 2:
          return(spr("  \33[30;47m%s\33[37;40m  ",l2as(number)));
     case 3:
          return(spr("  \33[30;47m%s\33[37;40m ",l2as(number)));
     case 4:
          return(spr(" \33[30;47m%s\33[37;40m ",l2as(number)));
     case 5:
          return(spr(" \33[30;47m%s\33[37;40m",l2as(number)));
     case 6:
          return(spr("\33[30;47m%s\33[37;40m",l2as(number)));
     default:
          return("Error!");
     }
}

/* A bar of 5 characters. */
char *bar(long percent)
{
     return(spr("%c%c%c%c%c",bar_char(percent),bar_char((percent-20)),bar_char((percent-40)),bar_char((percent-60)),bar_char((percent-80))));
}

char bar_char(long percent)
{
     if (percent >= 20L) {
          return('█');
     }
     switch (percent/5L) {
     case 1:
          return('░');
     case 2:
          return('▒');
     case 3:
          return('▓');
     }
     return(' ');
}

char *tv_splname(void)
{
     return(&SPLV->key[1]);
}

char *tv_spllvl(void)
{
     return(spr("%d",SPLV->level));
}

char *tv_splmp(void)
{
     return(spr("%d",SPLV->energy));
}

char *tv_splrng(void)
{
     return(splrng[SPLV->range-1]);
}

char *tv_splpot(void)
{
     return(spr("%d",SPLV->power));
}

char *tv_splitm1(void)
{
     return(spr("%d",SPLV->items[0]));
}

char *tv_splitm2(void)
{
     return(spr("%d",SPLV->items[1]));
}

char *tv_splitm3(void)
{
     return(spr("%d",SPLV->items[2]));
}

char *tv_splitm4(void)
{
     return(spr("%d",SPLV->items[3]));
}

char *tv_splitm5(void)
{
     return(spr("%d",SPLV->items[4]));
}

char *tv_splitm6(void)
{
     return(spr("%d",SPLV->items[5]));
}

char *tv_splitm7(void)
{
     return(spr("%d",SPLV->items[6]));
}

char *tv_splitm8(void)
{
     return(spr("%d",SPLV->items[7]));
}

char *tv_splitm1u(void)
{
     if (SPLV->consumed&1) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm2u(void)
{
     if (SPLV->consumed&2) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm3u(void)
{
     if (SPLV->consumed&4) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm4u(void)
{
     if (SPLV->consumed&8) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm5u(void)
{
     if (SPLV->consumed&16) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm6u(void)
{
     if (SPLV->consumed&32) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm7u(void)
{
     if (SPLV->consumed&64) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}

char *tv_splitm8u(void)
{
     if (SPLV->consumed&128) {
          return("Consumed");
     }
     else {
          return("Not Consumed");
     }
}
