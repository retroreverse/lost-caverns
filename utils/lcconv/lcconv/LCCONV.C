/*  LCCONV.C: moves the rooms of Lost Caverns from CHRGAME.DAT to CHRROOM.DAT  */

#include "gcomm.h"

struct newroom {
     char key[9];  /* +0x00 Record lookup key */
     long number;  /* +0x09 Record identifier */
     long exits[6];  /* +0x0D Destinations by direction */
     char name[40];  /* +0x25 Display name */
     char desc[321];  /* +0x4D Description shown to players */
     char okmsg[80];  /* +0x18E Successful entry message */
     char creator[30];  /* +0x1DE Author of the entry */
     long warp;  /* +0x1FC Destination room for a warp */
     int items[10];  /* +0x200 Item slots */
     int exitflg;  /* +0x214 Exit property bits */
     int minlvl;  /* +0x216 Minimum level for entry */
     int reqitem;  /* +0x218 Item needed for entry */
     long shop;  /* +0x21A Associated shop number */
     char nomsg[80];  /* +0x21E Denied entry message */
     int mon[5];  /* +0x26E Monster numbers by slot */
     char monnam[5][20];  /* +0x278 Monster names by slot */
     int monhp[5];  /* +0x2DC Remaining hit points by monster */
     char monoff[5];  /* +0x2E6 Attack ratings by monster */
     char mondef[5];  /* +0x2EB Defense ratings by monster */
     long diags[4];  /* +0x2F0 Diagonal room connections */
     char moncls[5];  /* +0x300 Monster classes by slot */
     char class;  /* +0x305 Monster class for this room */
     char anger[5];  /* +0x306 Hostility toward players */
     int open;  /* +0x30B Opening time in DOS format */
     int close;  /* +0x30D Closing time in DOS format */
     char spare[1000-783];  /* +0x30F Reserved space in the layout */
};

struct oldroom {
     char key[6];  /* +0x00 Record lookup key */
     int number;  /* +0x06 Record identifier */
     int exits[6];  /* +0x08 Destinations by direction */
     char name[40];  /* +0x14 Display name */
     char desc[401];  /* +0x3C Description shown to players */
     char creator[30];  /* +0x1CD Author of the entry */
     int warp;  /* +0x1EB Destination room for a warp */
     int items[10];  /* +0x1ED Item slots */
     int exitflg;  /* +0x201 Exit property bits */
     int minlvl;  /* +0x203 Minimum level for entry */
     int reqitem;  /* +0x205 Item needed for entry */
     int shop;  /* +0x207 Associated shop number */
     char nomsg[80];  /* +0x209 Denied entry message */
     int mon[5];  /* +0x259 Monster numbers by slot */
     char monnam[5][20];  /* +0x263 Monster names by slot */
     int monhp[5];  /* +0x2C7 Remaining hit points by monster */
     char monoff[5];  /* +0x2D1 Attack ratings by monster */
     char mondef[5];  /* +0x2D6 Defense ratings by monster */
     int diags[4];  /* +0x2DB Diagonal room connections */
     char moncls[5];  /* +0x2E3 Monster classes by slot */
     char class;  /* +0x2E8 Monster class for this room */
     char anger[5];  /* +0x2E9 Hostility toward players */
     int open;  /* +0x2EE Opening time in DOS format */
     int close;  /* +0x2F0 Closing time in DOS format */
     char spare[2030-754];  /* +0x2F2 Reserved space in the layout */
};

BTVFILE *gamebb,*roombb;  /* Source and destination database handles */
struct oldroom oldroom;  /* Working copy of the oldroom record */
struct newroom newroom;  /* Working copy of the newroom record */

/* Move room records from the game database into the separate room file. */
void
main(void)
{
     int i,n=2;
     char answer[10];  /* Reply to the current prompt */

     gamebb=opnbtv("CHRGAME.DAT",2030);
     roombb=opnbtv("CHRROOM.DAT",1000);
     printf("\n\nWelcome to the Lost Caverns Rooms Datafile Conversion Program.\n");
     printf("\nThis program will move your CHRGAME.DAT rooms into CHRROOM.DAT,");
     printf("\nWhich is required for Version 1.09 and later of Lost Caverns");
     printf("\n\nThis new datafile will end up being slightly less than half");
     printf("\nthe size of your original CHRGAME.DAT.  The new CHRROOM.DAT file");
     printf("\nwill permit you to surpass the 65,000 room limit imposed by earlier");
     printf("\nversions of Lost Caverns.\n\n");
     printf("\nBefore running this, it is recommended that you have a backup copy");
     printf("\nof CHRGAME.DAT.");
     printf("\n\nType \"GO\" to begin, or anything else to exit:");
     scanf("%s\n",answer);
     if (strcmp(answer,"GO")) {
          exit(0);
     }
     else {
          printf("Here We Go");
          setbtv(gamebb);
          alobtv(&oldroom,0);
          setmem(&newroom,1000,0);
          sprintf((char *)&newroom,"   %s",(char *)&oldroom);
          newroom.number=(unsigned)oldroom.number;
          newroom.exits[0]=(unsigned)oldroom.exits[0];
          newroom.exits[1]=(unsigned)oldroom.exits[1];
          newroom.exits[2]=(unsigned)oldroom.exits[2];
          newroom.exits[3]=(unsigned)oldroom.exits[3];
          newroom.exits[4]=(unsigned)oldroom.exits[4];
          newroom.exits[5]=(unsigned)oldroom.exits[5];
          strcpy(newroom.name,oldroom.name);
          strcpy(newroom.desc,oldroom.desc);
          strcpy(newroom.creator,oldroom.creator);
          newroom.warp=(unsigned)oldroom.warp;
          for (i=0 ; i < 10 ; i++) {
               newroom.items[i]=oldroom.items[i];
          }
          newroom.exitflg=oldroom.exitflg;
          newroom.minlvl=oldroom.minlvl;
          newroom.reqitem=oldroom.reqitem;
          newroom.shop=(unsigned)oldroom.shop;
          strcpy(newroom.nomsg,oldroom.nomsg);
          for (i=0 ; i < 5 ; i++) {
               newroom.mon[i]=oldroom.mon[i];
               strcpy(newroom.monnam[i],oldroom.monnam[i]);
               newroom.monoff[i]=oldroom.monoff[i];
               newroom.mondef[i]=oldroom.mondef[i];
               newroom.moncls[i]=oldroom.moncls[i];
               newroom.anger[i]=oldroom.anger[i];
          }
          newroom.diags[0]=(unsigned)oldroom.diags[0];
          newroom.diags[1]=(unsigned)oldroom.diags[1];
          newroom.diags[2]=(unsigned)oldroom.diags[2];
          newroom.diags[3]=(unsigned)oldroom.diags[3];
          newroom.class=oldroom.class;
          newroom.open=oldroom.open;
          newroom.close=oldroom.close;
          setbtv(roombb);
          insbtv(&newroom);
          setbtv(gamebb);
          while (agtbtv(&oldroom,&oldroom,0)) {
               printf("Copying Record #%d",n++);
               setmem(&newroom,1000,0);
               sprintf((char *)&newroom,"   %s",(char *)&oldroom);
               newroom.number=(unsigned)oldroom.number;
               newroom.exits[0]=(unsigned)oldroom.exits[0];
               newroom.exits[1]=(unsigned)oldroom.exits[1];
               newroom.exits[2]=(unsigned)oldroom.exits[2];
               newroom.exits[3]=(unsigned)oldroom.exits[3];
               newroom.exits[4]=(unsigned)oldroom.exits[4];
               newroom.exits[5]=(unsigned)oldroom.exits[5];
               strcpy(newroom.name,oldroom.name);
               strcpy(newroom.desc,oldroom.desc);
               strcpy(newroom.creator,oldroom.creator);
               newroom.warp=(unsigned)oldroom.warp;
               for (i=0 ; i < 10 ; i++) {
                    newroom.items[i]=oldroom.items[i];
               }
               newroom.exitflg=oldroom.exitflg;
               newroom.minlvl=oldroom.minlvl;
               newroom.reqitem=oldroom.reqitem;
               newroom.shop=(unsigned)oldroom.shop;
               strcpy(newroom.nomsg,oldroom.nomsg);
               for (i=0 ; i < 5 ; i++) {
                    newroom.mon[i]=oldroom.mon[i];
                    strcpy(newroom.monnam[i],oldroom.monnam[i]);
                    newroom.monoff[i]=oldroom.monoff[i];
                    newroom.mondef[i]=oldroom.mondef[i];
                    newroom.moncls[i]=oldroom.moncls[i];
                    newroom.anger[i]=oldroom.anger[i];
               }
               newroom.diags[0]=(unsigned)oldroom.diags[0];
               newroom.diags[1]=(unsigned)oldroom.diags[1];
               newroom.diags[2]=(unsigned)oldroom.diags[2];
               newroom.diags[3]=(unsigned)oldroom.diags[3];
               newroom.class=oldroom.class;
               newroom.open=oldroom.open;
               newroom.close=oldroom.close;
               setbtv(roombb);
               insbtv(&newroom);
               setbtv(gamebb);
          }
     }
}
