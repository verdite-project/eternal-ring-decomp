/* libmc.a: mceStorePwd (0x001E36D8..0x001E3760). */
#include "sdk/string.h"

extern char sceMcPwd[0x1000];

void mceStorePwd(void *arg) {
    char *pwd = arg;
    int n;

    if (pwd != 0) {
        if ((unsigned int)strlen((char *)((int)sceMcPwd | 0x20000000)) < 0x400) {
            n = strlen((char *)((int)sceMcPwd | 0x20000000));
        } else {
            n = 0x3FF;
        }

        memcpy(pwd, (char *)((int)sceMcPwd | 0x20000000), n);
        pwd[n] = 0;
    }
}
