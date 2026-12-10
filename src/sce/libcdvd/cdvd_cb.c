/* libcdvd.a: sceCdCallback (0x001D8050..0x001D8090). */
#include "sdk/libcdvd.h"

typedef void (*sceCdCBFunc)(int);

extern sceCdCBFunc D_0035141C;

sceCdCBFunc sceCdCallback(sceCdCBFunc func) {
    sceCdCBFunc old;

    if (sceCdSync(1) != 0) {
        return 0;
    }

    old = D_0035141C;
    D_0035141C = func;

    return old;
}
