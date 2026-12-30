/* Lost Caverns 1.19: records, the player's data area, flags and prototypes. */

/* ---- records of CHRMMI.DAT: monsters, moves, items, shops, spells and lockers, told apart by the
        first character of the key ---- */

struct locker {
     char key[11];                 /* "L" and the number                   */
     long gold;                    /* locker 1: the highest number in use  */
     long food;
     int items[100];
     int combo1;
     int combo2;
     int combo3;
     char userid[30];
     long unused;
     char locked;
     long room;
     int size;
     long maxgold;
     long maxfood;
     char spare[233];
};

struct item {
     char key[11];                 /* "I" and the number                   */
     unsigned number;
     int body;                     /* where it is worn: index of kinds[]   */
     char desc[401];
     char offense;
     char defense;
     char weight;
     char name[30];
     char level;                   /* needed to wear it                    */
     char energy;                  /* used up by each blow                 */
     int breaks;                   /* chance to break, of 1000             */
     int flags;                    /* IT_...                               */
     char spell[11];               /* what it does when used               */
     char spare[39];
};

struct shop {
     char key[11];                 /* "S" and the number                   */
     int number;                   /* room number + 10                     */
     char name[40];
     int items[10];
     int buy[10];                  /* prices; 0: not for sale              */
     char qty[10];
     int unused1;
     int unused2;
     int sell[10];                 /* prices; 0: the shop does not want it */
     char spare[378];
};

struct spell {
     char key[12];                 /* "2" and the name                     */
     char level;
     char energy;
     int items[8];                 /* items needed                         */
     char consumed;                /* a bit for each item that is used up  */
     char success[80];
     char failure[110];
     char range;                   /* 1 self, 2 player, 3 room, 4 direction, 5 all */
     char type;                    /* 1-23, see spell_effect()             */
     char power;
     long classes;                 /* a bit for each class that may cast   */
     char spare[277];
};

struct move {
     char key[12];                 /* "1" and the name                     */
     char level;
     char success;
     int damage;
     char hit[80];
     char miss[80];
     char creator[30];
     int energy;
     long races;
     long classes;
     char spell[11];
     char spare[283];
};

struct monster {
     char key[11];                 /* "M", class and number; "M", class and "CLASS" counts a class; "MONSTERS" */
     int number;
     char name[20];
     char desc[401];
     int maxhp;                    /* "...CLASS": monsters in the class; "MONSTERS": monsters in all rooms */
     int minhp;                    /* "MONSTERS": number of classes        */
     int gold;
     char offense;                 /* a dice code, see roll_dice()         */
     char defense;
     int items[10];                /* what it may leave behind             */
     char chance[10];              /* of 100, for each item                */
     char class;                   /* class of the rooms it lives in       */
     char most;                    /* most monsters in the room            */
     char anger;
     char spell[11];
     char greed;
     char alignment;
     char spare[22];
};

/* ---- records of the other files ---- */

struct player {                    /* CHRPLYR.DAT                          */
     char userid[30];
     char spare1[4];
     int body[10];
     int sack[20];
     int flags;
     char race;
     char class;
     char sex;
     char height;
     char weight;
     char str;
     char agi;
     char intel;
     char chr;
     char wis;
     char con;
     char level;
     long exp;
     long platinum;
     long gold;
     long unused;
     long food;
     int hp;
     char name[30];
     int maxhp;
     int energy;
     char off[10];
     char def[10];
     char wgt[10];
     char eng[10];
     char spare2[3];
     int breaks[10];
     long room;
     int deaths;
     char prompt;
     char spare3[1823];
};

struct help {                      /* CHRGHLP.DAT, variable length         */
     char key[49];                 /* see help_key(); the keyword alone is at 30 */
     char type;                    /* 1 help, 2 look, 3 a command          */
     char level;
     long races;
     long classes;
     char unused[4];
     long room;
     long newroom;                 /* type 3: where the keyword leads      */
     char spare[180];
     char text[1];
};

struct room {                      /* CHRROOM.DAT                          */
     char key[9];
     long number;                  /* from here on the same as struct chrvda, up to the monsters' items */
     long exits[6];                /* n s e w up down                      */
     char name[40];
     char desc[321];
     char okmsg[80];               /* shown when the way is free           */
     char creator[30];
     long warp;                    /* the room it sends players to         */
     int items[10];
     int exitflg;                  /* HIDDEN() and EXIT_WARP               */
     int minlvl;
     int reqitem;
     long shop;                    /* 0 none, 1 bank, 10 and up a shop     */
     char nomsg[80];               /* shown when the player may not go in  */
     unsigned mon[5];
     char monnam[5][20];
     int monhp[5];
     char monoff[5];
     char mondef[5];
     long diags[4];                /* ne nw se sw                          */
     char moncls[5];
     char class;                   /* monsters of this class appear        */
     char anger[5];
     int open;                     /* DOS times                            */
     int close;
     int gold;
     int flags;                    /* RM_...                               */
     char monspl[5][11];
     int monitm[5][10];
     int food;
     int mongld[5];                /* written with the index + 1           */
     char spare[47];
};

struct score {                     /* CHRHIGH.DAT                          */
     char key[41];                 /* level, experience and User-ID        */
     char userid[30];
     char level;
     long exp;
     char name[30];
     int deaths;
     char spare[399];
};

/* ---- in memory ---- */

struct session {                   /* one for each channel                 */
     long flags;                   /* S_...                                */
     int slot;                     /* item of the spell being edited       */
     char topic[30];               /* key of the last record listed        */
};

struct chrvda {                    /* a player in the game                 */
     long room;
     long exits[6];
     char rmname[40];
     char desc[321];
     char okmsg[80];
     char creator[30];
     long warp;
     int items[10];
     int exitflg;
     int minlvl;
     int reqitem;
     long shop;
     char nomsg[80];
     int mon[5];
     char monnam[5][20];
     int monhp[5];
     char monoff[5];
     char mondef[5];
     long diags[4];
     char moncls[5];
     char rmclass;
     char anger[5];
     char monspl[5][11];
     int monitm[5][10];
     int mongld[5];
     int open;
     int close;
     int rmgold;
     int rmfood;
     int rmflags;
     long lastroom;
     char unused1[20];
     int body[10];                 /* items worn                           */
     int armor;
     unsigned sack[20];
     int flags;                    /* P_...                                */
     char race;
     char class;
     char sex;
     char height;
     char weight;
     char str;
     char agi;
     char intel;
     char chr;
     char wis;
     char con;
     char level;
     long exp;
     long platinum;
     long unused2;
     long food;
     long gold;
     int hp;
     char name[30];
     int maxhp;
     int energy;
     char off[10];                 /* of the items worn                    */
     char def[10];
     char wgt[10];
     char eng[10];
     char invis;                   /* these three count down               */
     char paralyzed;
     char blind;
     char deaf;
     char speed;                   /* rooms walked lately                  */
     int shpitem[10];
     int shpbuy[10];
     int shpsell[10];
     char shpqty[10];
     char shpname[40];
     char slot;                    /* item chosen in the shop              */
     int shpunused1;
     int shpunused2;
     int breaks[10];
     char target;                  /* monster attacked last                */
     char queue[16];               /* attacks waiting, 1-5                 */
     char dir;                     /* 1-10: n s e w up down ne nw se sw    */
     char temper;                  /* attracts monsters                    */
     char stunned;
     int deaths;
     char prompt;                  /* style of the prompt, 0-5             */
     char unused3[2];
     char prompted;                /* 1: the prompt was the last output    */
};

struct itmvda {                    /* the same area in the item editor     */
     long number;
     char other1[64];              /* "other": the player's, not used here */
     char desc[401];
     char name[30];
     char other2[271];
     char spell[11];
     char other3[250];
     int flags;                    /* P_EDITING                            */
     char offense;
     char defense;
     char other4;
     char level;
     char weight;
     char energy;
     char body;
     char other5[17];
     long uses;                    /* IT_...                               */
     char other6[4];
     int breaks;
};

struct monvda {                    /* the same area in the monster editor  */
     char other1[68];
     char desc[401];
     char other2[144];
     int number;
     char other3[8];
     char name[20];
     char other4[80];
     int maxhp;
     int minhp;
     int gold;
     char other5[4];
     char offense;
     char class;
     char most;
     char temper;
     char other6;
     char defense;
     char greed;
     char alignment;
     char other7[29];
     char spell[11];
     char other8[210];
     int items[10];
     char other9[91];
     char shownclass;              /* never set, but shown as the class    */
     char other10[103];
     char chance[10];
     char other11[40];
     char slot;                    /* item being edited                    */
     char other12[126];
};

#define VDA ((struct chrvda *)vdaptr)
#define MOVV ((struct move *)vdaptr)
#define HLPV ((struct help *)vdaptr)
#define SPLV ((struct spell *)vdaptr)
#define ITMV ((struct itmvda *)vdaptr)
#define MONV ((struct monvda *)vdaptr)
#define TMPR ((struct room *)vdatmp)
#define VDP(n) ((struct chrvda *)vdaoff(n))

#define ROOMCOPY    833            /* bytes copied between struct room and struct chrvda: ends inside monitm */
#define EXITCOPY    772            /* bytes of them that clear_room_copy() clears */

/* chrvda.flags */
#define P_POISONED  1
#define P_DIZZY     2
#define P_VERBOSE   4              /* wants the descriptions of rooms      */
#define P_WARPED    8              /* warped once; a second warp leads home */
#define P_OVERRIDE  16             /* a sysop who may enter any room       */
#define P_DEBUG     32
#define P_EDITMODE  64             /* a sysop whose short edit commands work */
#define P_AUTO      128            /* attacks go on by themselves          */
#define P_EDITING   256            /* editing a room or item that exists   */

/* session.flags */
#define S_EDITING   1              /* the record exists                    */
#define S_DELETING  2

/* item.flags, itmvda.uses */
#define IT_FOOD     1
#define IT_MOVABLE  2
#define IT_USABLE   4

/* chrvda.rmflags, room.flags */
#define RM_PEACE    1              /* no fighting                          */
#define RM_TRAP     2
#define RM_POISON   4
#define RM_HEALING  8
#define RM_DARK     16
#define RM_SILENT   32
#define RM_TIRING   64
#define RM_LOCKERS  128

/* exitflg */
#define HIDDEN(way) (1<<(way))     /* ways 0-9                             */
#define EXIT_WARP   1024           /* whoever comes in is sent on          */

#define ALL_BITS    16777215L      /* all 24 classes or races              */
#define MAXPILE     9999           /* most gold or food in one place       */
#define UNIQUES     98             /* class of the unique monsters         */
#define CONJURED    99             /* class of the monsters made by spells */

/* CHRGAME.C */
void EXPORT init__chrgame(void);
int login_message(void);
void attack_task(int task);
int play(void);
void hang_up(void);
void midnight(void);
void play_command(void);

/* LCMOVE.C */
int try_move(void);
void show_move_menu(void);
void announce_walk(void);
void save_new_move(void);
void update_move(void);
int load_move(void);
void list_moves(void);
void back_to_move_menu(void);
void use_move(void);
void edit_moves(void);

/* LCITEM.C */
void save_item(void);
void show_sack(void);
void list_items(void);
int item_command(void);
int read_item(int number);
int has_item(int number);
void edit_items(void);
int weight_carried(void);
int worn_item(int part);
int worn_item_of(int part,int chan);

/* LCTICK.C */
void player_attacks(void);
void new_monsters(void);
void monster_attacks(void);
void pass_time(void);
void feed_monster(long number);
char *possessive(int chan);

/* LCCHAR.C */
void create_character(void);
int player_command(void);
void whisper(char *name,int word);
void list_players(void);

/* LCUTIL.C */
void clear_room_copy(void);
int room_is_open(void);
long random_between(long low,long high);
int use_components(void);
int find_player(int *chan);
int find_player_word(int *chan,int word);
char *split_name(char *name,int word,int scope,int *found);
int match_name(char *name,int scope,int exact);
void show_item_menu(void);
void show_main_menu(void);
void make_actcode(void);
int licensed_users(void);
void shut_down(void);
void delete_account(char *userid);
int new_room_edited(int quit);
int monster_edited(int quit);
int item_edited(int quit);
void add_room(char class);
void update_room(void);
void save_room(void);
int valid_name(char *name);
int roll_dice(int dicecode);
int die_sides(int dicecode);
char *dice_text(int dicecode);
int parse_dice(char *text);
int die_kind(char *text);
void create_samples(void);
void load_commands(void);
long kill_experience(void);

/* LCWALK.C */
int walk_command(void);
void wander(long number);

/* LCVARS.C */
void register_textvars(void);
char *tv_hp(void);
char *tv_class(void);
char *tv_race(void);
char *tv_init_class(void);
char *tv_color_cls(void);
char *tv_list_cls(void);
char *tv_init_race(void);
char *tv_color_rac(void);
char *tv_list_rac(void);
char *tv_listclass(void);
char *tv_listrace(void);
char *tv_curdir(void);
char *tv_plyr(void);
char *tv_sex(void);
char *tv_height(void);
char *tv_weight(void);
char *tv_maxhp(void);
char *tv_lvl(void);
char *tv_exper(void);
char *tv_invis(void);
char *tv_pois(void);
char *tv_ac(void);
char *tv_str(void);
char *tv_agi(void);
char *tv_int(void);
char *tv_wis(void);
char *tv_chr(void);
char *tv_con(void);
char *tv_energy(void);
char *tv_maxenergy(void);
char *tv_gold(void);
char *tv_platinum(void);
char *tv_food(void);
char *tv_encum(void);
char *tv_maxen(void);
char *tv_expnext(void);
char *tv_ubody(void);
char *tv_lbody(void);
char *tv_lfhand(void);
char *tv_rthand(void);
char *tv_head(void);
char *tv_neck(void);
char *tv_feet(void);
char *tv_lfarm(void);
char *tv_rtarm(void);
char *tv_hands(void);
char *worn_text(int number);
char *tv_inv1(void);
char *tv_inv2(void);
char *tv_inv3(void);
char *tv_inv4(void);
char *tv_inv5(void);
char *tv_inv6(void);
char *tv_inv7(void);
char *tv_inv8(void);
char *tv_inv9(void);
char *tv_inv10(void);
char *tv_inv11(void);
char *tv_inv12(void);
char *tv_inv13(void);
char *tv_inv14(void);
char *tv_inv15(void);
char *tv_inv16(void);
char *tv_inv17(void);
char *tv_inv18(void);
char *tv_inv19(void);
char *tv_inv20(void);
char *sack_text(int number);
char *tv_hlproom(void);
char *tv_hlptype(void);
char *tv_hlptopic(void);
char *tv_hlplvl(void);
char *tv_rname(void);
char *tv_rnum(void);
char *tv_rcls(void);
char *tv_rdesc(void);
char *tv_rgold(void);
char *tv_rfood(void);
char *tv_othusn(void);
char *tv_othplyrname(void);
char *tv_nofiteroom(void);
char *tv_traproom(void);
char *tv_poisonroom(void);
char *tv_healroom(void);
char *tv_darkroom(void);
char *tv_silentroom(void);
char *tv_sleepyroom(void);
char *tv_lockerroom(void);
char *tv_exn(void);
char *tv_exs(void);
char *tv_exe(void);
char *tv_exw(void);
char *tv_exne(void);
char *tv_exnw(void);
char *tv_exse(void);
char *tv_exsw(void);
char *tv_exa(void);
char *tv_exb(void);
char *tv_othhp(void);
char *tv_othmaxhp(void);
char *tv_othenergy(void);
char *tv_othmaxenergy(void);
char *tv_othfood(void);
char *tv_foodbar(void);
char *tv_healbar(void);
char *tv_enerbar(void);
char *center_number(long number);
char *center_hidden(long number);
char *bar(long percent);
char bar_char(long percent);
char *tv_splname(void);
char *tv_spllvl(void);
char *tv_splmp(void);
char *tv_splrng(void);
char *tv_splpot(void);
char *tv_splitm1(void);
char *tv_splitm2(void);
char *tv_splitm3(void);
char *tv_splitm4(void);
char *tv_splitm5(void);
char *tv_splitm6(void);
char *tv_splitm7(void);
char *tv_splitm8(void);
char *tv_splitm1u(void);
char *tv_splitm2u(void);
char *tv_splitm3u(void);
char *tv_splitm4u(void);
char *tv_splitm5u(void);
char *tv_splitm6u(void);
char *tv_splitm7u(void);
char *tv_splitm8u(void);

/* LCMONST.C */
int misc_command(void);
void edit_monsters(void);
void spawn_monster(long number);
void spawn_unique(long number);
void show_monster_menu(void);
void confirm_monster(void);
void list_monsters(void);
void save_new_monster(void);
void update_monster(void);
void show_prompt(int chan);
void refresh_prompt(int chan);
int count_lines(char *text);
int last_line_length(char *text);
void monster_spell(int chan,int place);
char more_anger(int health,char anger);
char less_anger(int health,char anger);
void output(int chan);

/* LCHIGH.C */
void open_scores(void);
void save_score(void);
void delete_score(char *userid);
void show_scores(void);
void close_scores(void);

/* LCSYSOP.C */
int sysop_command(void);
void wipe_next_room(void);
void wipe_room(long number);
void clear_next_room(void);
void clear_room(long number);

/* LCPLAYR.C */
void kill_player(int chan);
void stun_player(int chan);
int is_visible(int chan);
int target_score(int chan);
int in_room(int chan,long number);
int is_playing(int chan);
int in_game(int chan);
void provoke(int chan);
void blindness_fades(int chan);
void deafness_fades(int chan);
void recover_energy(int chan);
void recover_slowly(int chan);
void recover_health(int chan);
void poisoned_room(int chan);
int poison_hurts(int chan);
int eat(int chan);
void invisibility_fades(int chan);
void calm_down(int chan);
void grow_angry(int chan);
void output_awake(int chan);
void update_armor(void);
void update_armor_of(int chan);
void dizziness_fades(int chan);
int is_stunned(int chan);
int is_dying(int chan);
void wake_up(int chan);
void gain_level(void);
int buy_attribute(void);
int raise_attribute(char *attribute,long *price);
void roll_character(void);
int load_player(void);
void save_player(void);
int weight_limit(void);

/* LCROOM.C */
int pick_victim(long number);
void anger_room(long number);
void tell_others(long number);
void tell_others_prompt(long number);
void tell_room(long number);
void tell_room_prompt(long number);
void tell_here(void);
void tell_neighbors(long number);
int is_next_to(int chan,long number);
void create_first_room(void);
void look_at_room(long number);
void show_room_text(void);
long exit_to(char way);
void show_exits(void);
void show_players(void);
int show_players_in(long number);
void show_neighbors(void);
void show_room(long number);
int direction(char *word);
long next_room(void);
void connect_room(long number);
void next_free_exit(void);
void turn_around(void);
int opposite(int dir);
int direction_to(long number);
void edit_exits(void);
void warp(void);
int room_edited(int quit);
int load_room(void);
void enter_room(void);

/* LCLOOK.C */
void look_command(void);
void look_sack(int slot);
void look_floor(int slot);
void look_monster(int place);
void look_next_room(long number);
void look_player(int chan);
void look_self(void);
int look_keyword(void);
void describe_player(int chan);

/* LCSHOP.C */
void shopping(void);
int load_shop(void);
void show_shop(void);

/* LCSPELL.C */
void edit_spells(void);
int cast_command(void);
void cast_spell(void);
int can_cast(void);
void spell_effect(int chan);
void save_spell(void);
void list_spells(void);
void show_spell(void);
void remove_bonuses(int chan);
void add_bonuses(int chan);

/* LCHELP.C */
void edit_help(void);
void list_help(void);
void show_help(void);
void list_all_help(void);
int show_keyword(char *key);
int room_keyword(void);
char *help_key(void);
int help_edited(int quit);

/* LCLOCK.C */
int locker_command(void);
void locker_input(void);
void put_item(int slot,int number);
void get_item(int slot,int number);
void get_gold(int amount,int number);
void get_food(int amount,int number);
void put_gold(int amount,int number);
void put_food(int amount,int number);
int free_locker_slot(void);
int free_sack_slot(void);
void buy_locker(int kind);
void collect_rent(void);
void load_locker_options(void);

/* CHRGAME.C */
extern char *kinds[9];
extern char attcnt;
extern int nummons;
extern long modrsv[9];
extern long lastclr;
extern char sholon;
extern struct btvblk *gamebb;
extern struct btvblk *highbb;
extern struct btvblk *roombb;
extern struct btvblk *plyrbb;
extern struct btvblk *helpbb;
extern FILE *gamemb;
extern char actcode[11];
extern char regist;
extern unsigned highitem;
extern char monanger;
extern char attrate;
extern int curclass;
extern long highlock;
extern long highroom;
extern int chrstt;
extern int maxusers;
extern int hlthst;
extern int maxrac;
extern int maxcls;
extern int wipecyc;
extern int goldxch;
extern int platxch;
extern int goldstar;
extern int platstar;
extern long cntwip;
extern long cntclr;
extern int monrsv;
extern int monbir;
extern int monrat;
extern int maxmons;
extern int movefreq;
extern char *classes[25];
extern char *races[25];
extern char *dfspsc;
extern char *dfspfl;
extern char *splrng[5];
extern char *spltyp[23];
extern char *bodypart[10];
extern char *strength[20];
extern char *smarts[5];
extern char *charisma[8];
extern char *wornon[10];
extern char *dirstg[11];
extern char *shtstg[11];
extern int lockcost[3];
extern int locksize[3];
extern long lockgold[3];
extern long lockfood[3];
extern char cmdrsv[14];
extern char *shopadd;
extern char *dropcmd;
extern char *ridecmd;
extern char *dbugcmd;
extern char *nummcmd;
extern char *wipecmd;
extern char *wipacmd;
extern char *warpcmd;
extern char *shopcmd;
extern char *shopdcmd;
extern char *showcmd;
extern char *editcmd;
extern char *edmdcmd;
extern char *highcmd;
extern char *aacmd;
extern char *invcmd;
extern char *entcmd;
extern char *statcmd;
extern char *stat2cmd;
extern char *yellcmd;
extern char *yell2cmd;
extern char *get2cmd;
extern char *getcmd;
extern char *reacmd;
extern char *rea2cmd;
extern char *vercmd;
extern char *hlp2cmd;
extern char *buycmd;
extern char *castcmd;
extern char *lcmd;
extern char *lookcmd;
extern char *acmd;
extern char *atcmd;
extern char *hlpcmd;
extern char *cookcmd;
extern char *hpcmd;
extern char *foodcmd;
extern char *expcmd;
extern char *sackcmd;
extern char *eqcmd;
extern char *goldcmd;
extern char *stat3cmd;
extern char *clercmd;
extern char *cleracmd;
extern char *givecmd;
extern char *spwncmd;
extern char *usrcmd;
extern char *suiccmd;
extern char *fleecmd;
extern char *usecmd;
extern char *hlkcmd;
extern char *olkcmd;
extern char *llkcmd;
extern char *blkcmd;
extern char *lkrtcmd;
extern char *delrmcmd;
extern char *delplcmd;
extern struct session *sessions;
extern struct session *session;
extern struct monster monster;
extern struct room room;
extern struct help help;
extern struct move move;
extern struct spell spell;
extern struct player player;
extern struct shop shop;
extern struct item item;
extern struct locker locker;
/* LCVARS.C */
extern long racemask;
extern long clsmask;
extern char racecnt;
extern char clscnt;

/* of the host; its headers do not declare it */
extern int msgbyts;
