#include "sdk/sifrpc.h"
#include "sdk/libpad.h"
#include "sdk/eekernel.h"
#include "sdk/string.h"

void scePadStateIntToStr(unsigned int state, char *str) {
    if (state < 8) {
        strcpy(str, scePadStateStr[state]);
    } else {
        *str = D_003573F0[0];
    }
}
