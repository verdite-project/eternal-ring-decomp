/* libmc.a member libmc.o */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"
#include <sifcmd.h>
#include "sdk/libmc.h"
#include "sdk/string.h"

/* R5900 opcodes with no C spelling.  Defined in this member. */
#define SYNC() __asm__ __volatile__("sync" : : : "memory")
#define EI() __asm__ __volatile__(".word 0x42000038" : : : "memory")

/* the auxiliary block of a file call: the file information sceMcSetFileInfo
   copies whole from its caller, and the new name sceMcRename gives */
typedef struct { /* field names derived */
    char info[0x20];
    char name[0x20];
} AuxReq; /* derived name */

/* the request block of the calls that name a file: the card, the call's
   flags, the directory-entry count sceMcGetDir asks for, and the buffer the
   answer goes to */
typedef struct { /* field names derived */
    int port;
    int slot;
    int flags;
    int maxent;
    void *data;
    char name[0x400];
} NameReq; /* derived name */

/* The member's .data in link order: the build stamp, the number of the call
   in flight that sceMcSync completes, and the semaphore every entry point
   takes, -1 until sceMcInit creates it. */
extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern int *sceMcInfoType;
extern int *sceMcInfoFree;
extern int *sceMcInfoFormat;
extern AuxReq sceMcAux;
extern char sceMcCmd[0x30];
extern NameReq sceMcName;
extern char sceMcRecv[0xC0];
extern char sceMcRdata[0x40];

void mceGetInfoApdx(void *arg) {
    int *info = (int *)((unsigned int)arg | 0x20000000);

    if (sceMcInfoType) {
        *sceMcInfoType = info[0];
    }

    if (sceMcInfoFree) {
        *sceMcInfoFree = info[1];
    }

    if (sceMcInfoFormat) {
        *sceMcInfoFormat = info[36];
    }
}
