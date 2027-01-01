/* Lost Caverns 1.19: records, the player's data area, flags and prototypes. */

/* ---- records of CHRMMI.DAT: monsters, moves, items, shops, spells and lockers, told apart by the
        first character of the key ---- */

#ifdef GCWINNT
#ifndef LEVEL3
#define LEVEL3 0
#endif
typedef short LC_INT;
typedef unsigned short LC_UINT;
#pragma option -a1
#else
typedef int LC_INT;
typedef unsigned LC_UINT;
#endif

struct locker {
     char key[11];                 /* +0x00 "L" and the number                   */
     long gold;                    /* +0x0B locker 1: the highest number in use  */
     long food;  /* +0x0F Food reserves */
     LC_INT items[100];  /* +0x13 Item slots */
     LC_INT combo1;  /* +0xDB First combination number */
     LC_INT combo2;  /* +0xDD Second combination number */
     LC_INT combo3;  /* +0xDF Third combination number */
     char userid[30];  /* +0xE1 BBS account identifier */
     long unused;  /* +0xFF Reserved space in the layout */
     char locked;  /* +0x103 Locker access state */
     long room;  /* +0x104 Room number */
     LC_INT size;  /* +0x108 Storage capacity */
     long maxgold;  /* +0x10A Gold storage limit */
     long maxfood;  /* +0x10E Food storage limit */
     char spare[233];  /* +0x112 Reserved space in the layout */
};

struct item {
     char key[11];                 /* +0x00 "I" and the number                   */
     LC_UINT number;  /* +0x0B Record identifier */
     LC_INT body;                     /* +0x0D where it is worn: index of kinds[]   */
     char desc[401];  /* +0x0F Description shown to players */
     char offense;  /* +0x1A0 Attack rating */
     char defense;  /* +0x1A1 Defense rating */
     char weight;  /* +0x1A2 Weight used for encumbrance */
     char name[30];  /* +0x1A3 Display name */
     char level;                   /* +0x1C1 needed to wear it                    */
     char energy;                  /* +0x1C2 used up by each blow                 */
     LC_INT breaks;                   /* +0x1C3 chance to break, of 1000             */
     LC_INT flags;                    /* +0x1C5 IT_...                               */
     char spell[11];               /* +0x1C7 what it does when used               */
     char spare[39];  /* +0x1D2 Reserved space in the layout */
};

struct shop {
     char key[11];                 /* +0x00 "S" and the number                   */
     LC_INT number;                   /* +0x0B room number + 10                     */
     char name[40];  /* +0x0D Display name */
     LC_INT items[10];  /* +0x35 Item slots */
     LC_INT buy[10];                  /* +0x49 prices; 0: not for sale              */
     char qty[10];  /* +0x5D Requested quantity */
     LC_INT unused1;  /* +0x67 Reserved space in the layout */
     LC_INT unused2;  /* +0x69 Reserved space in the layout */
     LC_INT sell[10];                 /* +0x6B prices; 0: the shop does not want it */
     char spare[378];  /* +0x7F Reserved space in the layout */
};

struct spell {
     char key[12];                 /* +0x00 "2" and the name                     */
     char level;  /* +0x0C Required character level */
     char energy;  /* +0x0D Available energy */
     LC_INT items[8];                 /* +0x0E items needed                         */
     char consumed;                /* +0x1E a bit for each item that is used up  */
     char success[80];  /* +0x1F Chance of a successful move */
     char failure[110];  /* +0x6F Failure message */
     char range;                   /* +0xDD 1 self, 2 player, 3 room, 4 direction, 5 all */
     char type;                    /* +0xDE 1-23, see spell_effect()             */
     char power;  /* +0xDF Effect strength */
     long classes;                 /* +0xE0 a bit for each class that may cast   */
     char spare[277];  /* +0xE4 Reserved space in the layout */
};

struct move {
     char key[12];                 /* +0x00 "1" and the name                     */
     char level;  /* +0x0C Required character level */
     char success;  /* +0x0D Chance of a successful move */
     LC_INT damage;  /* +0x0E Encoded damage roll */
     char hit[80];  /* +0x10 Message on a successful move */
     char miss[80];  /* +0x60 Message on a failed move */
     char creator[30];  /* +0xB0 Author of the entry */
     LC_INT energy;  /* +0xCE Available energy */
     long races;  /* +0xD0 Eligible race mask */
     long classes;  /* +0xD4 Eligible class mask */
     char spell[11];  /* +0xD8 Associated spell key */
     char spare[283];  /* +0xE3 Reserved space in the layout */
};

struct monster {
     char key[11];                 /* +0x00 "M", class and number; "M", class and "CLASS" counts a class; "MONSTERS" */
     LC_INT number;  /* +0x0B Record identifier */
     char name[20];  /* +0x0D Display name */
     char desc[401];  /* +0x21 Description shown to players */
     LC_INT maxhp;                    /* +0x1B2 "...CLASS": monsters in the class; "MONSTERS": monsters in all rooms */
     LC_INT minhp;                    /* +0x1B4 "MONSTERS": number of classes        */
     LC_INT gold;  /* +0x1B6 Gold balance */
     char offense;                 /* +0x1B8 a dice code, see roll_dice()         */
     char defense;  /* +0x1B9 Defense rating */
     LC_INT items[10];                /* +0x1BA what it may leave behind             */
     char chance[10];              /* +0x1CE of 100, for each item                */
     char class;                   /* +0x1D8 class of the rooms it lives in       */
     char most;                    /* +0x1D9 most monsters in the room            */
     char anger;  /* +0x1DA Hostility toward players */
     char spell[11];  /* +0x1DB Associated spell key */
     char greed;  /* +0x1E6 Tendency to collect loot */
     char alignment;  /* +0x1E7 Character alignment */
     char spare[22];  /* +0x1E8 Reserved space in the layout */
};

/* ---- records of the other files ---- */

struct player {                    /* CHRPLYR.DAT                          */
     char userid[30];  /* +0x00 BBS account identifier */
     char spare1[4];  /* +0x1E Reserved space in the layout */
     LC_INT body[10];  /* +0x22 Equipment by body slot */
     LC_INT sack[20];  /* +0x36 Item numbers carried in the pack */
     LC_INT flags;  /* +0x5E Packed option bits */
     char race;  /* +0x60 Character race */
     char class;  /* +0x61 Character class */
     char sex;  /* +0x62 Character sex */
     char height;  /* +0x63 Character height */
     char weight;  /* +0x64 Weight used for encumbrance */
     char str;  /* +0x65 Strength rating */
     char agi;  /* +0x66 Agility rating */
     char intel;  /* +0x67 Intelligence rating */
     char chr;  /* +0x68 Charisma rating */
     char wis;  /* +0x69 Wisdom rating */
     char con;  /* +0x6A Constitution rating */
     char level;  /* +0x6B Character level */
     long exp;  /* +0x6C Accumulated experience */
     long platinum;  /* +0x70 Platinum balance */
     long gold;  /* +0x74 Gold balance */
     long unused;  /* +0x78 Reserved space in the layout */
     long food;  /* +0x7C Food reserves */
     LC_INT hp;  /* +0x80 Current hit points */
     char name[30];  /* +0x82 Display name */
     LC_INT maxhp;  /* +0xA0 Hit point ceiling */
     LC_INT energy;  /* +0xA2 Available energy */
     char off[10];  /* +0xA4 Attack modifiers by slot */
     char def[10];  /* +0xAE Defense modifiers by slot */
     char wgt[10];  /* +0xB8 Weight by equipment slot */
     char eng[10];  /* +0xC2 Energy costs by slot */
     char spare2[3];  /* +0xCC Reserved space in the layout */
     LC_INT breaks[10];  /* +0xCF Chance of equipment breaking */
     long room;  /* +0xE3 Room number */
     LC_INT deaths;  /* +0xE7 Recorded death count */
     char prompt;  /* +0xE9 Prompt selection */
     char spare3[1823];  /* +0xEA Reserved space in the layout */
};

struct help {                      /* CHRGHLP.DAT, variable length         */
     char key[49];                 /* +0x00 see help_key(); the keyword alone is at 30 */
     char type;                    /* +0x31 1 help, 2 look, 3 a command          */
     char level;  /* +0x32 Required character level */
     long races;  /* +0x33 Eligible race mask */
     long classes;  /* +0x37 Eligible class mask */
     char unused[4];  /* +0x3B Reserved space in the layout */
     long room;  /* +0x3F Room number */
     long newroom;                 /* +0x43 type 3: where the keyword leads      */
     char spare[180];  /* +0x47 Reserved space in the layout */
     char text[1];  /* +0xFB Variable-length help text */
};

struct room {                      /* CHRROOM.DAT                          */
     char key[9];  /* +0x00 Record lookup key */
     long number;                  /* +0x09 from here on the same as struct chrvda, up to the monsters' items */
     long exits[6];                /* +0x0D n s e w up down                      */
     char name[40];  /* +0x25 Display name */
     char desc[321];  /* +0x4D Description shown to players */
     char okmsg[80];               /* +0x18E shown when the way is free           */
     char creator[30];  /* +0x1DE Author of the entry */
     long warp;                    /* +0x1FC the room it sends players to         */
     LC_INT items[10];  /* +0x200 Item slots */
     LC_INT exitflg;                  /* +0x214 HIDDEN() and EXIT_WARP               */
     LC_INT minlvl;  /* +0x216 Minimum level for entry */
     LC_INT reqitem;  /* +0x218 Item needed for entry */
     long shop;                    /* +0x21A 0 none, 1 bank, 10 and up a shop     */
     char nomsg[80];               /* +0x21E shown when the player may not go in  */
     LC_UINT mon[5];  /* +0x26E Monster numbers by slot */
     char monnam[5][20];  /* +0x278 Monster names by slot */
     LC_INT monhp[5];  /* +0x2DC Remaining hit points by monster */
     char monoff[5];  /* +0x2E6 Attack ratings by monster */
     char mondef[5];  /* +0x2EB Defense ratings by monster */
     long diags[4];                /* +0x2F0 ne nw se sw                          */
     char moncls[5];  /* +0x300 Monster classes by slot */
     char class;                   /* +0x305 monsters of this class appear        */
     char anger[5];  /* +0x306 Hostility toward players */
     LC_INT open;                     /* +0x30B DOS times                            */
     LC_INT close;  /* +0x30D Closing time in DOS format */
     LC_INT gold;  /* +0x30F Gold balance */
     LC_INT flags;                    /* +0x311 RM_...                               */
     char monspl[5][11];  /* +0x313 Monster spells by slot */
     LC_INT monitm[5][10];  /* +0x34A Items held by each monster */
     LC_INT food;  /* +0x3AE Food reserves */
     LC_INT mongld[5];                /* +0x3B0 written with the index + 1           */
     char spare[47];  /* +0x3BA Reserved space in the layout */
};

struct score {                     /* CHRHIGH.DAT                          */
     char key[41];                 /* +0x00 level, experience and User-ID        */
     char userid[30];  /* +0x29 BBS account identifier */
     char level;  /* +0x47 Character level */
     long exp;  /* +0x48 Accumulated experience */
     char name[30];  /* +0x4C Display name */
     LC_INT deaths;  /* +0x6A Recorded death count */
     char spare[399];  /* +0x6C Reserved space in the layout */
};

/* ---- in memory ---- */

struct session {                   /* one for each channel                 */
     long flags;                   /* +0x00 S_...                                */
     LC_INT slot;                     /* +0x04 item of the spell being edited       */
     char topic[30];               /* +0x06 key of the last record listed        */
};

struct chrvda {                    /* a player in the game                 */
     long room;  /* +0x00 Room number */
     long exits[6];  /* +0x04 Destinations by direction */
     char rmname[40];  /* +0x1C Room display name */
     char desc[321];  /* +0x44 Description shown to players */
     char okmsg[80];  /* +0x185 Successful entry message */
     char creator[30];  /* +0x1D5 Author of the entry */
     long warp;  /* +0x1F3 Destination room for a warp */
     LC_INT items[10];  /* +0x1F7 Item slots */
     LC_INT exitflg;  /* +0x20B Exit property bits */
     LC_INT minlvl;  /* +0x20D Minimum level for entry */
     LC_INT reqitem;  /* +0x20F Item needed for entry */
     long shop;  /* +0x211 Associated shop number */
     char nomsg[80];  /* +0x215 Denied entry message */
     LC_INT mon[5];  /* +0x265 Monster numbers by slot */
     char monnam[5][20];  /* +0x26F Monster names by slot */
     LC_INT monhp[5];  /* +0x2D3 Remaining hit points by monster */
     char monoff[5];  /* +0x2DD Attack ratings by monster */
     char mondef[5];  /* +0x2E2 Defense ratings by monster */
     long diags[4];  /* +0x2E7 Diagonal room connections */
     char moncls[5];  /* +0x2F7 Monster classes by slot */
     char rmclass;  /* +0x2FC Room class number */
     char anger[5];  /* +0x2FD Hostility toward players */
     char monspl[5][11];  /* +0x302 Monster spells by slot */
     LC_INT monitm[5][10];  /* +0x339 Items held by each monster */
     LC_INT mongld[5];  /* +0x39D Gold held by each monster */
     LC_INT open;  /* +0x3A7 Opening time in DOS format */
     LC_INT close;  /* +0x3A9 Closing time in DOS format */
     LC_INT rmgold;  /* +0x3AB Gold on the floor */
     LC_INT rmfood;  /* +0x3AD Food on the floor */
     LC_INT rmflags;  /* +0x3AF Room property bits */
     long lastroom;  /* +0x3B1 Previous room number */
     char unused1[20];  /* +0x3B5 Reserved space in the layout */
     LC_INT body[10];                 /* +0x3C9 items worn                           */
     LC_INT armor;  /* +0x3DD Combined armor rating */
     LC_UINT sack[20];  /* +0x3DF Item numbers carried in the pack */
     LC_INT flags;                    /* +0x407 P_...                                */
     char race;  /* +0x409 Character race */
     char class;  /* +0x40A Character class */
     char sex;  /* +0x40B Character sex */
     char height;  /* +0x40C Character height */
     char weight;  /* +0x40D Weight used for encumbrance */
     char str;  /* +0x40E Strength rating */
     char agi;  /* +0x40F Agility rating */
     char intel;  /* +0x410 Intelligence rating */
     char chr;  /* +0x411 Charisma rating */
     char wis;  /* +0x412 Wisdom rating */
     char con;  /* +0x413 Constitution rating */
     char level;  /* +0x414 Character level */
     long exp;  /* +0x415 Accumulated experience */
     long platinum;  /* +0x419 Platinum balance */
     long unused2;  /* +0x41D Reserved space in the layout */
     long food;  /* +0x421 Food reserves */
     long gold;  /* +0x425 Gold balance */
     LC_INT hp;  /* +0x429 Current hit points */
     char name[30];  /* +0x42B Display name */
     LC_INT maxhp;  /* +0x449 Hit point ceiling */
     LC_INT energy;  /* +0x44B Available energy */
     char off[10];                 /* +0x44D of the items worn                    */
     char def[10];  /* +0x457 Defense modifiers by slot */
     char wgt[10];  /* +0x461 Weight by equipment slot */
     char eng[10];  /* +0x46B Energy costs by slot */
     char invis;                   /* +0x475 these three count down               */
     char paralyzed;  /* +0x476 Remaining paralysis time */
     char blind;  /* +0x477 Remaining blindness time */
     char deaf;  /* +0x478 Remaining deafness time */
     char speed;                   /* +0x479 rooms walked lately                  */
     LC_INT shpitem[10];  /* +0x47A Shop item numbers */
     LC_INT shpbuy[10];  /* +0x48E Shop purchase prices */
     LC_INT shpsell[10];  /* +0x4A2 Shop sale prices */
     char shpqty[10];  /* +0x4B6 Shop stock quantities */
     char shpname[40];  /* +0x4C0 Shop display name */
     char slot;                    /* +0x4E8 item chosen in the shop              */
     LC_INT shpunused1;  /* +0x4E9 Shpunused1 */
     LC_INT shpunused2;  /* +0x4EB Shpunused2 */
     LC_INT breaks[10];  /* +0x4ED Chance of equipment breaking */
     char target;                  /* +0x501 monster attacked last                */
     char queue[16];               /* +0x502 attacks waiting, 1-5                 */
     char dir;                     /* +0x512 1-10: n s e w up down ne nw se sw    */
     char temper;                  /* +0x513 attracts monsters                    */
     char stunned;  /* +0x514 Remaining stun time */
     LC_INT deaths;  /* +0x515 Recorded death count */
     char prompt;                  /* +0x517 style of the prompt, 0-5             */
     char unused3[2];  /* +0x518 Reserved space in the layout */
     char prompted;                /* +0x51A 1: the prompt was the last output    */
};

struct itmvda {                    /* the same area in the item editor     */
     long number;  /* +0x00 Record identifier */
     char other1[64];              /* +0x04 "other": the player's, not used here */
     char desc[401];  /* +0x44 Description shown to players */
     char name[30];  /* +0x1D5 Display name */
     char other2[271];  /* +0x1F3 Editor slot 2, purpose unconfirmed */
     char spell[11];  /* +0x302 Associated spell key */
     char other3[250];  /* +0x30D Editor slot 3, purpose unconfirmed */
     LC_INT flags;                    /* +0x407 P_EDITING                            */
     char offense;  /* +0x409 Attack rating */
     char defense;  /* +0x40A Defense rating */
     char other4;  /* +0x40B Editor slot 4, purpose unconfirmed */
     char level;  /* +0x40C Character level */
     char weight;  /* +0x40D Weight used for encumbrance */
     char energy;  /* +0x40E Available energy */
     char body;  /* +0x40F Equipment by body slot */
     char other5[17];  /* +0x410 Editor slot 5, purpose unconfirmed */
     long uses;                    /* +0x421 IT_...                               */
     char other6[4];  /* +0x425 Editor slot 6, purpose unconfirmed */
     LC_INT breaks;  /* +0x429 Chance of equipment breaking */
};

struct monvda {                    /* the same area in the monster editor  */
     char other1[68];  /* +0x00 Editor slot 1, purpose unconfirmed */
     char desc[401];  /* +0x44 Description shown to players */
     char other2[144];  /* +0x1D5 Editor slot 2, purpose unconfirmed */
     LC_INT number;  /* +0x265 Record identifier */
     char other3[8];  /* +0x267 Editor slot 3, purpose unconfirmed */
     char name[20];  /* +0x26F Display name */
     char other4[80];  /* +0x283 Editor slot 4, purpose unconfirmed */
     LC_INT maxhp;  /* +0x2D3 Hit point ceiling */
     LC_INT minhp;  /* +0x2D5 Minimum starting hit points */
     LC_INT gold;  /* +0x2D7 Gold balance */
     char other5[4];  /* +0x2D9 Editor slot 5, purpose unconfirmed */
     char offense;  /* +0x2DD Attack rating */
     char class;  /* +0x2DE Character class */
     char most;  /* +0x2DF Maximum simultaneous monsters */
     char temper;  /* +0x2E0 Temper */
     char other6;  /* +0x2E1 Editor slot 6, purpose unconfirmed */
     char defense;  /* +0x2E2 Defense rating */
     char greed;  /* +0x2E3 Tendency to collect loot */
     char alignment;  /* +0x2E4 Character alignment */
     char other7[29];  /* +0x2E5 Editor slot 7, purpose unconfirmed */
     char spell[11];  /* +0x302 Associated spell key */
     char other8[210];  /* +0x30D Editor slot 8, purpose unconfirmed */
     LC_INT items[10];  /* +0x3DF Item slots */
     char other9[91];  /* +0x3F3 Editor slot 9, purpose unconfirmed */
     char shownclass;              /* +0x44E never set, but shown as the class    */
     char other10[103];  /* +0x44F Editor slot 10, purpose unconfirmed */
     char chance[10];  /* +0x4B6 Probability of success */
     char other11[40];  /* +0x4C0 Editor slot 11, purpose unconfirmed */
     char slot;                    /* +0x4E8 item being edited                    */
     char other12[126];  /* +0x4E9 Editor slot 12, purpose unconfirmed */
};

#ifdef GCWINNT
#pragma option -a.
#endif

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
LC_INT login_message(void);
void attack_task(int task);
LC_INT play(void);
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
LC_INT new_room_edited(LC_INT quit);
LC_INT monster_edited(LC_INT quit);
LC_INT item_edited(LC_INT quit);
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
LC_INT room_edited(LC_INT quit);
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
LC_INT help_edited(LC_INT quit);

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
extern char *kinds[9];  /* Wearable item categories */
extern char attcnt;  /* Attack task counter */
extern int nummons;  /* Total monsters in play */
extern long modrsv[9];  /* Reserved module storage */
extern long lastclr;  /* Time of the previous attack task */
extern char sholon;  /* Show the logon notice */
extern struct btvblk *gamebb;  /* Game record database */
extern struct btvblk *highbb;  /* Score database */
extern struct btvblk *roombb;  /* Room database */
extern struct btvblk *plyrbb;  /* Character database */
extern struct btvblk *helpbb;  /* Help database */
#ifdef GCWINNT
extern HMCVFILE gamemb;  /* Game message file */
#else
extern FILE *gamemb;  /* Game message file */
#endif
extern char actcode[11];  /* Activation text buffer */
extern char regist;  /* Module registration state */
extern unsigned highitem;  /* Highest assigned item number */
extern char monanger;  /* Seconds between monster attacks */
extern char attrate;  /* Interval between attack updates */
extern int curclass;  /* Number of monster classes */
extern long highlock;  /* Highest locker number */
extern long highroom;  /* Highest room number */
extern int chrstt;  /* BBS state assigned to the game */
extern int maxusers;  /* Player limit */
extern int hlthst;  /* Initial health ceiling */
extern int maxrac;  /* Race count limit */
extern int maxcls;  /* Class count limit */
extern int wipecyc;  /* Delay between room wipes */
extern int goldxch;  /* Gold cost of a platinum piece */
extern int platxch;  /* Gold received per platinum piece */
extern int goldstar;  /* Starting gold balance */
extern int platstar;  /* Starting platinum balance */
extern long cntwip;  /* Next room to wipe */
extern long cntclr;  /* Next room to clear */
extern int monrsv;  /* Reserved monster setting */
extern int monbir;  /* Delay between spawns */
extern int monrat;  /* Monsters per room */
extern int maxmons;  /* Limit on active monsters */
extern int movefreq;  /* Monster wandering frequency */
extern char *classes[25];  /* Class names */
extern char *races[25];  /* Race names */
extern char *dfspsc;  /* Default spell success message */
extern char *dfspfl;  /* Default spell failure message */
extern char *splrng[5];  /* Spell range descriptions */
extern char *spltyp[23];  /* Spell effect names */
extern char *bodypart[10];  /* Equipment slot names */
extern char *strength[20];  /* Strength descriptions */
extern char *smarts[5];  /* Intelligence descriptions */
extern char *charisma[8];  /* Charisma descriptions */
extern char *wornon[10];  /* Body locations for equipment */
extern char *dirstg[11];  /* Direction names */
extern char *shtstg[11];  /* Short direction names */
extern int lockcost[3];  /* Locker prices by size */
extern int locksize[3];  /* Item capacity by locker tier */
extern long lockgold[3];  /* Gold limit by locker tier */
extern long lockfood[3];  /* Food limit by locker tier */
extern char cmdrsv[14];  /* Cmdrsv */
extern char *shopadd;  /* Command word from SHOPADD */
extern char *dropcmd;  /* Command word from DROPCMD */
extern char *ridecmd;  /* Command word from RIDECMD */
extern char *dbugcmd;  /* Command word from DBUGCMD */
extern char *nummcmd;  /* Command word from NUMMCMD */
extern char *wipecmd;  /* Command word from WIPECMD */
extern char *wipacmd;  /* Command word from WIPACMD */
extern char *warpcmd;  /* Command word from WARPCMD */
extern char *shopcmd;  /* Command word from SHOPCMD */
extern char *shopdcmd;  /* Command word from SHOPDCMD */
extern char *showcmd;  /* Command word from SHOWCMD */
extern char *editcmd;  /* Command word from EDITCMD */
extern char *edmdcmd;  /* Command word from EDMDCMD */
extern char *highcmd;  /* Command word from HIGHCMD */
extern char *aacmd;  /* Command word from AACMD */
extern char *invcmd;  /* Command word from INVCMD */
extern char *entcmd;  /* Command word from ENTCMD */
extern char *statcmd;  /* Command word from STATCMD */
extern char *stat2cmd;  /* Command word from STAT2CMD */
extern char *yellcmd;  /* Command word from YELLCMD */
extern char *yell2cmd;  /* Command word from YELL2CMD */
extern char *get2cmd;  /* Command word from GET2CMD */
extern char *getcmd;  /* Command word from GETCMD */
extern char *reacmd;  /* Command word from REACMD */
extern char *rea2cmd;  /* Command word from REA2CMD */
extern char *vercmd;  /* Command word from VERCMD */
extern char *hlp2cmd;  /* Command word from HLP2CMD */
extern char *buycmd;  /* Command word from BUYCMD */
extern char *castcmd;  /* Command word from CASTCMD */
extern char *lcmd;  /* Command word from LCMD */
extern char *lookcmd;  /* Command word from LOOKCMD */
extern char *acmd;  /* Command word from ACMD */
extern char *atcmd;  /* Command word from ATCMD */
extern char *hlpcmd;  /* Command word from HLPCMD */
extern char *cookcmd;  /* Command word from COOKCMD */
extern char *hpcmd;  /* Command word from HPCMD */
extern char *foodcmd;  /* Command word from FOODCMD */
extern char *expcmd;  /* Command word from EXPCMD */
extern char *sackcmd;  /* Command word from SACKCMD */
extern char *eqcmd;  /* Command word from EQCMD */
extern char *goldcmd;  /* Command word from GOLDCMD */
extern char *stat3cmd;  /* Command word from STAT3CMD */
extern char *clercmd;  /* Command word from CLERCMD */
extern char *cleracmd;  /* Command word from CLERACMD */
extern char *givecmd;  /* Command word from GIVECMD */
extern char *spwncmd;  /* Command word from SPWNCMD */
extern char *usrcmd;  /* Command word from USRCMD */
extern char *suiccmd;  /* Command word from SUICCMD */
extern char *fleecmd;  /* Command word from FLEECMD */
extern char *usecmd;  /* Command word from USECMD */
extern char *hlkcmd;  /* Command word from HLKCMD */
extern char *olkcmd;  /* Command word from OLKCMD */
extern char *llkcmd;  /* Command word from LLKCMD */
extern char *blkcmd;  /* Command word from BLKCMD */
extern char *lkrtcmd;  /* Command word from LKRTCMD */
extern char *delrmcmd;  /* Command word from DELRMCMD */
extern char *delplcmd;  /* Command word from DELPLCMD */
extern struct session *sessions;  /* Game sessions by channel */
extern struct session *session;  /* Working copy of the session record */
extern struct monster monster;  /* Working copy of the monster record */
extern struct room room;  /* Working copy of the room record */
extern struct help help;  /* Working copy of the help record */
extern struct move move;  /* Working copy of the move record */
extern struct spell spell;  /* Working copy of the spell record */
extern struct player player;  /* Working copy of the player record */
extern struct shop shop;  /* Working copy of the shop record */
extern struct item item;  /* Working copy of the item record */
extern struct locker locker;  /* Working copy of the locker record */
/* LCVARS.C */
extern long racemask;  /* Racemask */
extern long clsmask;  /* Clsmask */
extern char racecnt;  /* Next race to display */
extern char clscnt;  /* Next class to display */

/* of the host; its headers do not declare it */
extern int msgbyts;  /* Msgbyts */
