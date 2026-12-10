/* libpad.a: scePadGetFrameCount (0x001D6760..0x001D6780). */
#include "sdk/libpad.h"

extern int scePadGetDmaStr(int port, int slot);

int scePadGetFrameCount(int port, int slot) {
    return *(int *)(scePadGetDmaStr(port, slot) + 0x58);
}
