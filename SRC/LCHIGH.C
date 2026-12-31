/* The high scores. */

#include "gcomm.h"
#include "majorbbs.h"
#include "bbsutils.h"
#include "chrgame.h"
#include "lc.h"

struct score score;                /* not in LC.H: declared there, its own file would come out differently */

/* Open the high score database. */
void open_scores(void)
{
     highbb=opnbtv("CHRHIGH.DAT",sizeof(struct score));
}

/* Record the player's current score. */
void save_score(void)
{
     setbtv(highbb);
     if (acqbtv(NULL,usaptr->userid,1)) {
          delbtv();
     }
     setmem(&score,sizeof(score),0);
     strcpy(score.key,spr("%c%10.10ld%29.29s",VDA->level,VDA->exp,usaptr->userid));
     score.level=VDA->level;
     score.deaths=VDA->deaths;
     score.exp=VDA->exp;
     strcpy(score.name,VDA->name);
     strcpy(score.userid,usaptr->userid);
     dinsbtv(&score);
     rstbtv();
}

/* Remove the player's score entry. */
void delete_score(char *userid)
{
     setbtv(highbb);
     if (acqbtv(NULL,userid,1)) {
          delbtv();
     }
     rstbtv();
}

/* Display the standings in score order. */
void show_scores(void)
{
     int i;

     setbtv(highbb);
     setmbk(gamemb);
     prfmsg(HIGHHD);
     if (ahibtv(&score,0)) {
          prfmsg(HIGLIN,1,score.level,spr("%ld",score.exp),score.userid,score.name);
     }
     for (i=0 ; i < 9 ; i++) {
          if (altbtv(&score,score.key,0)) {
               prfmsg(HIGLIN,i+2,score.level,spr("%ld",score.exp),score.userid,score.name);
          }
     }
     if (ahibtv(&score,2) && score.deaths > 0) {
          prfmsg(HIGHMKIL,score.userid,score.name,score.deaths);
     }
     rstmbk();
     rstbtv();
     output(usrnum);
}

/* Release the high score database. */
void close_scores(void)
{
     clsbtv(highbb);
}
