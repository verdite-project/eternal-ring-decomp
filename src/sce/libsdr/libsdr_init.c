/* Streaming audio RPC client binding. */
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"

int sceSdRemoteInit(void) {
    int i;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&sound_remote_client, 0x80000701, 0) < 0) {
            printf("error \n");
            while (1) {
            }
        }

        i = 10000;
        while (--i != -1) {
        }

        if (sound_remote_client.serve != 0) {
            break;
        }
    }

    FlushCache(0);

    return 1;
}
