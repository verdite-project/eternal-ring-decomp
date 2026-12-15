/*
 * sce/libcdvd/libcdvd_internal.h  (derived name: the file name is ours)
 *
 * libcdvd's declarations that are not public SDK API: cdvd000.o's command
 * state (the semaphores, the RPC buffers and client records' companions, the
 * callback words), the command pre-checks and the callback and delay helpers
 * the other members call.  Each declaration is the definition's in
 * sce/libcdvd, which includes this header.
 */
#ifndef SCE_LIBCDVD_LIBCDVD_INTERNAL_H
#define SCE_LIBCDVD_LIBCDVD_INTERNAL_H

#include "sdk/libcdvd.h"
#include "sdk/sifrpc.h"

/* Read command sent by RPC. The three addresses occupy one EE word each. */
typedef struct {
    int lsn;
    int sectors;
    unsigned int buf;
    sceCdRMode mode;
    unsigned int intr_data;
    unsigned int cur_pos;
} CdReadCmd;

/* The command semaphore and busy word are shared with the callback thread. */
extern volatile int D_003513E0;
extern volatile int D_003513EC;
extern sceSifRpcClientData D_01B77300;
extern int D_01B77380[36];
extern CdReadCmd D_01B77440;
extern int D_01B777C0;
extern const char D_00357598[];
extern int sceCdAppThreadId;
/* Callback state shared with the CD command thread. */
extern volatile int D_003513E8;
extern volatile int D_003513F0;
extern int D_003513F4;
extern int D_003513F8;
extern int D_003513FC;
extern int D_00351400;
extern int D_00351404;
extern int D_00351408;
extern int D_0035140C;
extern int D_00351410;
extern int D_00351414;
extern sceSifRpcClientData D_01B78488;
extern int D_01B78550;
extern sceSifRpcClientData D_01B784B0;
extern int D_01B78560;
extern int SCE_CD_debug;
extern int _sceCd_ncmd_semid;
/* Polling must reload the system command semaphore ID. */
extern volatile int _sceCd_scmd_semid;
/* volatile: sceCdSetEEReadMode sets the EE read-mode word from any thread */
extern volatile int _sceCd_ee_read_mode;
/* volatile: the pending-callback id the callback thread polls and clears */
extern volatile int sceCdCbfunc_num;
extern int _sceCd_ncmdrdata[];
extern int _sceCd_ncmdsdata[];
extern int _sceCd_rd_intr_data[];
extern int _sceCd_Read_cur_pos[];
extern sceSifRpcClientData _sceCd_cd_ncmd;
extern int _sceCd_scmdrdata[];
extern sceSifRpcClientData _sceCd_cd_scmd;

int ncmd_prechk(int cmd);
int _sceCd_scmd_prechk(int cmd);
void cd_callback(void *data);
void cd_read_intr(void *pkt);
int sceCdNcmdDiskReady(void);
void sceCdDelayThread(unsigned short ticks);
void CB_DelayTh(int id, unsigned short time, void *arg); /* file-scope asm in cdvd000.c */
int PowerOffCB(void);
void _Cdvd_cbLoop(void *arg);
void cdvd_exit(void);
void cmd_sem_init(void);
#endif /* SCE_LIBCDVD_LIBCDVD_INTERNAL_H */
