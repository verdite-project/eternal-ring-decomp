/* libmc.a member libmc.o */
#include <stdio.h>
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libmc.h>
#include <string.h>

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
extern char sceMcRdata[0x40];

typedef struct {   /* field names derived */
    int n0;        /* 0x00 */
    int n1;        /* 0x04 */
    char *d0;      /* 0x08 */
    char *d1;      /* 0x0C */
    char b0[0x40]; /* 0x10 */
    char b1[0x70]; /* 0x50 */
} FixAlign;        /* derived name */

void mceIntrReadFixAlign(void *arg)
{
    FixAlign *p;
    char *d;
    int i;

    p = (FixAlign *)((unsigned int)arg | 0x20000000);
    if (p->n0 != 0) {
        d = p->d0;
        for (i = 0; i < p->n0; i++) {
            *d++ = p->b0[i];
        }
    }
    if (p->n1 != 0) {
        d = p->d1;
        for (i = 0; i < p->n1; i++) {
            *d++ = p->b1[i];
        }
    }
}
