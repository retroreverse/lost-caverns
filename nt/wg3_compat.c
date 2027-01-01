/* Worldgroup 3.x NT compatibility wrappers for Lost Caverns (CHRGAME.DLL). */
#include "gcomm.h"
#include "majorbbs.h"
#include "lc.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Compile-time verification of packed on-disk Btrieve & VDA record sizes. */
typedef char check_locker_size[sizeof(struct locker) == 507 ? 1 : -1];
typedef char check_item_size[sizeof(struct item) == 505 ? 1 : -1];
typedef char check_shop_size[sizeof(struct shop) == 505 ? 1 : -1];
typedef char check_spell_size[sizeof(struct spell) == 505 ? 1 : -1];
typedef char check_move_size[sizeof(struct move) == 510 ? 1 : -1];
typedef char check_monster_size[sizeof(struct monster) == 510 ? 1 : -1];
typedef char check_player_size[sizeof(struct player) == 2057 ? 1 : -1];
typedef char check_help_size[sizeof(struct help) == 252 ? 1 : -1];
typedef char check_room_size[sizeof(struct room) == 1001 ? 1 : -1];
typedef char check_score_size[sizeof(struct score) == 507 ? 1 : -1];
typedef char check_chrvda_size[sizeof(struct chrvda) == 1307 ? 1 : -1];
typedef char check_itmvda_size[sizeof(struct itmvda) == 1067 ? 1 : -1];
typedef char check_monvda_size[sizeof(struct monvda) == 1383 ? 1 : -1];

/* Undocumented DOS host global set in init__chrgame() to outbsz - 384. */
int msgbyts = 0;

static char btv_scratch[16384];

/* Open a Btrieve database through the Worldgroup 3.x NT DFA layer. */
DFAFILE *opnbtv(char *fn, int sz) {
    return dfaOpen(fn, (USHORT)sz, NULL);
}

/* Select the active DFA file handle for subsequent Btrieve calls. */
void setbtv(DFAFILE *fp) {
    dfaSetBlk(fp);
}

/* Restore the previously active DFA file handle. */
void rstbtv(void) {
    dfaRstBlk();
}

/* Close a DFA file handle (NULL-safe). */
void clsbtv(DFAFILE *fp) {
    if (fp != NULL) {
        dfaClose(fp);
    }
}

/* Try to fetch an exact key match into the caller's buffer (NULL-safe). */
int acqbtv(void *buf, void *key, int knum) {
    return dfaAcqEQ(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum);
}

/* Try to read the record at or above the key through DFA. */
int agebtv(void *buf, void *key, int knum) {
    return dfaAcqGE(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum);
}

/* Try to read the record above the key through DFA. */
int agtbtv(void *buf, void *key, int knum) {
    return dfaAcqGT(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum);
}

/* Try to read the record at the high end of the index through DFA. */
int ahibtv(void *buf, int knum) {
    return dfaAcqHI(buf != NULL ? buf : (void *)btv_scratch, (SHORT)knum);
}

/* Try to read the record at or below the key through DFA. */
int alebtv(void *buf, void *key, int knum) {
    return dfaAcqLE(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum);
}

/* Try to read the record below the key through DFA. */
int altbtv(void *buf, void *key, int knum) {
    return dfaAcqLT(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum);
}

/* Position the DFA cursor equal to the key without copying a record. */
int qeqbtv(void *key, int knum) {
    return dfaQueryEQ(key, (SHORT)knum);
}

/* Insert a new fixed-length record into the active DFA file. */
void insbtv(void *buf) {
    dfaInsert(buf);
}

/* Insert a record returning status instead of aborting on duplicate key. */
int dinsbtv(void *buf) {
    return dfaInsertDup(buf);
}

/* Insert a variable-length record from the supplied buffer. */
void invbtv(void *buf, int len) {
    dfaInsertV(buf, (USHORT)len);
}

/* Update the current record in the active DFA file. */
void updbtv(void *buf) {
    dfaUpdate(buf);
}

/* Update the current record returning status instead of aborting on duplicate key. */
int dupdbtv(void *buf) {
    return dfaUpdateDup(buf);
}

/* Update the current record with a variable-length buffer. */
void upvbtv(void *buf, int len) {
    dfaUpdateV(buf, (USHORT)len);
}

/* Delete the current record from the active DFA file. */
void delbtv(void) {
    dfaDelete();
}

#ifdef __cplusplus
}
#endif
