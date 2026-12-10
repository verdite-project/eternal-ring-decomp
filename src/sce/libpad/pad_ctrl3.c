/* libpad.a: scePadInfoPressMode..scePadExitPressMode (0x001D7030..0x001D70A0). */
#include "sdk/libpad.h"

extern int scePadSetButtonInfo(int port, int slot, int info);

int scePadInfoPressMode(int port, int slot) {
    return scePadGetButtonMask(port, slot) == 0x3FFFF;
}

int scePadEnterPressMode(int port, int slot) {
    return scePadSetButtonInfo(port, slot, 0xFFF);
}

int scePadExitPressMode(int port, int slot) {
    return scePadSetButtonInfo(port, slot, 0);
}
