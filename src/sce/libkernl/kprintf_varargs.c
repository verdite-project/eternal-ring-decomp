/* libkernl.a(kprintf.o): kprintf, scePrintf (0x001D1B08..0x001D1BC0). */
#include <libkernl_internal.h>

typedef void (*PutcharFn)(int c);

extern PutcharFn D_0035127C;

extern void _printf(char *fmt, char *ap);

void kprintf(char *fmt, ...) {
    void *va = (char *)__builtin_next_arg(fmt) - 0x38;

    _printf(fmt, va);
}

void scePrintf(char *fmt, ...) {
    void *va = (char *)__builtin_next_arg(fmt) - 0x38;
    PutcharFn save = D_0035127C;

    D_0035127C = deci2Putchar;
    _printf(fmt, va);
    D_0035127C = save;
}
