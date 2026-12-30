/*  LCCONV.C: moves the rooms of Lost Caverns from CHRGAME.DAT to CHRROOM.DAT  */

#include "gcomm.h"

struct newroom {
     char key[9];
     long number;
     long exits[6];
     char name[40];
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
     char class;
     char anger[5];
     int open;
     int close;
     char spare[1000-783];
};

struct oldroom {
     char key[6];
     int number;
     int exits[6];
     char name[40];
     char desc[401];
     char creator[30];
     int warp;
     int items[10];
     int exitflg;
     int minlvl;
     int reqitem;
     int shop;
     char nomsg[80];
     int mon[5];
     char monnam[5][20];
     int monhp[5];
     char monoff[5];
     char mondef[5];
     int diags[4];
     char moncls[5];
     char class;
     char anger[5];
     int open;
     int close;
     char spare[2030-754];
};

BTVFILE *gamebb,*roombb;
struct oldroom oldroom;
struct newroom newroom;

void
main(void)
{
     int i,n=2;
     char answer[10];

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
