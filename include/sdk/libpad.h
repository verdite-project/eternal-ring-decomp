/*
 * sdk/libpad.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (libpad.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SDK_LIBPAD_H
#define SDK_LIBPAD_H

#include "types.h"
#include "sdk/sifrpc.h"

typedef struct {
    unsigned char data[32];
    unsigned char pad_20[16];
    unsigned char act[4][4];
    unsigned char comb[4][4];
    unsigned short mode[4];
    int frame;
    unsigned char pad_5C[4];
    int size;
    unsigned char unk_64;
    unsigned char unk_65;
    unsigned char unk_66;
    unsigned char unk_67;
    unsigned char unk_68;
    unsigned char unk_69;
    unsigned char unk_6A;
    unsigned char unk_6B;
    unsigned char pad_6C[4];
    unsigned char state;
    unsigned char req_state;
    unsigned char unk_72;
    unsigned char pad_73[13];
} PadDmaArea;

typedef struct {
    int stat;
    int mode;
    int lock;
    PadDmaArea *dma_area;
    unsigned int iop_buf;
    unsigned int pad_14[3];
    Uint128 cmd_buf[4];
} PadSlotWork;

extern PadSlotWork pad_slots[2][8];
extern sceSifRpcClientData scePadClient[2];
extern int scePadRpcBuf[32];
extern int scePadInited;
extern const char D_00357398[];
extern const char D_00357370[];
extern char *scePadStateStr[8];
extern char *D_00351378[];
extern const char D_003573F0[];

void func_001D6280(int port, int slot);
PadDmaArea *scePadGetDmaStr(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadSetReqState(int port, int slot, int state);
int scePadSetButtonInfo(int port, int slot, int mask);
int scePadEnterPressMode(int port, int slot); /* definition in sce/ */
int scePadExitPressMode(int port, int slot); /* definition in sce/ */
int scePadGetButtonMask(int port, int slot); /* definition in sce/ */
int scePadGetModVersion(void); /* definition in sce/ */
int scePadGetReqState(int port, int slot); /* definition in sce/ */
int scePadGetState(int port, int slot); /* definition in sce/ */
int scePadInfoAct(int port, int slot, int act, int term); /* definition in sce/ */
int scePadInfoMode(int port, int slot, int term, int index); /* definition in sce/ */
int scePadInfoPressMode(int port, int slot); /* definition in sce/ */
int scePadInit(int a0); /* definition in sce/ */
int scePadInit2(int a0); /* definition in sce/ */
int scePadPortOpen(int port, int slot, void *addr); /* definition in sce/ */
int scePadRead(int port, int slot, void *data); /* definition in sce/ */
int scePadSetActAlign(int port, int slot, char *act); /* definition in sce/ */
int scePadSetActDirect(int port, int slot, unsigned char *act); /* definition in sce/ */
int scePadSetMainMode(int port, int slot, int mode, int option); /* definition in sce/ */
#endif /* SDK_LIBPAD_H */
