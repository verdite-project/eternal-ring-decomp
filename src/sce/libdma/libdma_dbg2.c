/* libdma.a: debug stubs func_001D5160 and func_001D5188 (0x001D5160..0x001D5198). */
#include "sdk/stdio.h"

extern const char D_00357270[];
extern const char D_00357298[];

int func_001D5160(void) {
    printf(D_00357270);

    return 0;
}

void func_001D5188(void) {
    printf(D_00357298);
}
