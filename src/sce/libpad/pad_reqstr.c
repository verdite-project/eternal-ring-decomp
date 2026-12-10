/* libpad.a: scePadReqIntToStr (0x001D69D8..0x001D6A18). */
#include "sdk/string.h"
#include "sdk/libpad.h"

extern char *D_00351378[];
extern const char D_003573F0[];

void scePadReqIntToStr(unsigned int state, char *str) {
    if (state < 4) {
        strcpy(str, D_00351378[state]);
    } else {
        *str = D_003573F0[0];
    }
}
