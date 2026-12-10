/* libkernl.a(kprintf.o): printfloat (0x001D1410..0x001D15B0). */
#include <libkernl_internal.h>

typedef void (*PutcharFn)(int c);

extern PutcharFn D_0035127C;

extern int ftoi(unsigned long long a);

void printfloat(double v) {
    double zero = 0.0;
    int e = 0;
    int n;

    if (v < zero) {
        v = zero - v;
        D_0035127C('-');
    }

    if (v < 0.1) {
        while (v < 0.1) {
            v *= 10.0;
            e--;
        }
    } else if (v >= 1.0) {
        while (v >= 1.0) {
            v /= 10.0;
            e++;
        }
    }

    v *= 1000000.0;
    n = ftoi(v);
    kprintf("0.%d", n);
    if (e >= 0) {
        kprintf("e+%d", e);
    } else {
        kprintf("e%d", e);
    }
}
