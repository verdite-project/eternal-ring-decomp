#include "common.h"
#include "sdk/sifrpc.h"
#include "sdk/stdio.h"
#include <libkernl_internal.h>

int sceSifIsAliveIop(void) {
    int t = sceSifGetReg(4) & 0x10000;

    return t != 0;
}

int sceSifSyncIop(void) {
    if (sceSifGetReg(4) & 0x40000) {
        sceSifSetReg(4, 0x40000);
        sceTtyInit();

        return 1;
    }

    return 0;
}

int sceSifRebootIop(const char *img) {
    static const char loader[] = "rom0:UDNL ";
    char command[80];
    const char *path;
    const char *prefix = loader;
    /* Reuse the scan cursor for output. Only the command buffer is writable. */
    char *cursor = (char *)img;

    while (*cursor) {
        cursor++;
    }

    if (sizeof(loader) + (uptr)cursor - (uptr)img > sizeof(command)) {
        printf("too long parameter '%s'\n", img);

        return 0;
    }

    sceSifInitRpc(0);
    path = img;
    /* Retail expects an integer result here. The void prototype changes the prefix copy. */
    CALL_UNPROTOTYPED(s32, sceSifExitRpc, (void))();
    cursor = command;
    while (*prefix) {
        *cursor++ = *prefix++;
    }

    while (*path) {
        *cursor++ = *path++;
    }

    *cursor = 0;

    return sceSifResetIop(command, 0);
}
