/* libkernl.a(kprintf.o): func_001D1348. */
#include <libkernl_internal.h>

/* builds the IEEE double bit pattern of a, like ftoi in reverse, but returns that pattern
   converted as an unsigned integer, not reinterpreted */
double func_001D1348(long long a) {
    long long m;
    long e = 0;
    long long sign = 0;
    long exp;

    if (a == 0) {
        return 0;
    }

    m = a;
    if (a < 0) {
        m = -a;
        sign = 0x8000LL << 48;
    }

    while (m != 1) {
        m >>= 1;
        e++;
    }

    exp = e + 1023;
    if (e < 53) {
        a <<= (int)(64 - e);
        a >>= 12;
    }

    return (unsigned long long)(sign | (exp << 52) | a);
}
