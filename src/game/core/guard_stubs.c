/* Reserved-stack guard check stubs. */
#include "game/core.h"

s32 System_GuardCheckStubA(const char *filename, void *target) {
    /* Keep the stack reservation of the file check stub. */
    u8 reserved[0x80];

    (void)filename;
    (void)target;
    (void)reserved;

    return 1;
}

s32 System_GuardCheckStubB(void) {
    /* Keep the stack reservation of the file check stub. */
    u8 reserved[0x80];

    (void)reserved;

    return 1;
}
