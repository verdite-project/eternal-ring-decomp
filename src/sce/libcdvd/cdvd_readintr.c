/* libcdvd.a: cd_read_intr, cmd_sem_init, cdvd_exit (0x001D82F8..0x001D8478). */
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

typedef struct {
    int size1;
    int size2;
    char *dest1;
    char *dest2;
    char buf1[64];
    char buf2[64];
} CdReadEnd;

extern int D_003513E0;
extern int D_003513E8;
extern int D_003513EC;
extern int sceCdCbThreadId;

extern void cd_callback(void *data);

void cd_read_intr(void *pkt) {
    CdReadEnd *r = (CdReadEnd *)((unsigned int)pkt | 0x20000000);
    char *dst;
    int i;

    if (r->size1 > 0) {
        dst = r->dest1;
        for (i = 0; i < r->size1; i++) {
            dst[i] = r->buf1[i];
        }
    }

    if (r->size2 > 0) {
        dst = r->dest2;
        for (i = 0; i < r->size2; i++) {
            dst[i] = r->buf2[i];
        }
    }

    cd_callback((void *)&sceCdCbfunc_num);
}

void cmd_sem_init(void) {
    struct SemaParam buf;

    if (D_003513E0 == -1 || _sceCd_scmd_semid == -1) {
        buf.option = 0;
        buf.initCount = 1;
        buf.maxCount = 1;
        *(volatile int *)&D_003513E0 = CreateSema(&buf);
        _sceCd_scmd_semid = CreateSema(&buf);
        buf.initCount = 0;
        *(volatile int *)&D_003513E8 = CreateSema(&buf);
        *(volatile int *)&D_003513EC = 0;
    }
}

void cdvd_exit(void) {
    if (sceCdCbThreadId != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(*(volatile int *)&D_003513E8);
    }

    DeleteSema(D_003513E0);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(D_003513E8);
}
