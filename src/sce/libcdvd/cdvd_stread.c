/* libcdvd.a: sceCdStRead (0x001DA6C0..0x001DA838). */
#include "sdk/stdio.h"
#include "sdk/sifrpc.h"
#include "sdk/libcdvd.h"
#include <libcdvd_internal.h>

extern int sceCdStStarted;
extern sceCdRMode sceCdStMode;

int sceCdStRead(int sectors, void *buf, int mode, int *err) {
    int req_size;
    int got;
    unsigned int r;
    unsigned int n;
    int e;
    int rerr;

    req_size = sectors;
    if (SCE_CD_debug > 0) {
        printf("sceCdStRead call read size= %d mode= %d\n", sectors);
    }

    if (sceCdStStarted == 0) {
        return 0;
    }

    rerr = 0;
    got = 0;
    sceSifWriteBackDCache(buf, sectors << 11);
    if (mode != 0) {
        do {
            r = sceCdStream(0, req_size - got, (char *)buf + (got << 11), 2, &sceCdStMode);
            n = r & 0xFFFF;
            e = r >> 16;
            got += n;
            if (e != 0) {
                rerr = e;
                if (SCE_CD_debug > 0) {
                    printf("sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n",
                            got, n, req_size, e);
                }
            }
        } while (got != req_size && (e == 0 || n != 0));

        if (SCE_CD_debug > 0) {
            printf("sceCdStRead BLK Read Ended\n");
        }

        *err = rerr;
    } else {
        r = sceCdStream(0, sectors, buf, 2, &sceCdStMode);
        e = r >> 16;
        got = r & 0xFFFF;
        *err = e;
    }

    return got;
}
