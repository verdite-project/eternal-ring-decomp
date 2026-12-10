#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

typedef struct {
    int pad00[3];
    int dmaArea;
    char rest[0x60 - 16];
} PadSlot16;

extern sceSifRpcClientData scePadClient[2];
extern PadSlot16 scePadSlot[2][8];
extern int scePadInited;
extern int scePadRpcBuf[32];
extern char *scePadStateStr[8];
extern char *scePadReqStr[3];
extern const char D_003573F0[];

void scePadStateIntToStr(unsigned int state, char *str) {
    if (state < 8) {
        strcpy(str, scePadStateStr[state]);
    } else {
        *str = D_003573F0[0];
    }
}
