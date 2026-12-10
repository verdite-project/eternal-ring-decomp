/* libkernl.a(kprintf.o): _printf (0x001D15B0..0x001D1B08). */
#include <libkernl_internal.h>

typedef void (*PutcharFn)(int c);

extern PutcharFn D_0035127C;

extern void printfloat(double v);

/* every argument takes one 8-byte slot of the register save area kprintf builds */
#define ARG(ap, type) (*(type *)(((ap) += 8) - 8))

/* The kernel printf core behind kprintf and scePrintf: writes fmt through the putchar
 * hook. Conversions: %d %u %o %x (with l and h), %c, %s, %e and %f (via printfloat). */
void _printf(char *fmt, char *ap) {
    char buf[32];
    char *p;
    char *pad;
    long v;
    int mod;
    int width;
    int digit1;
    int digit2;
    char *fill;
    float f;
    char *s;

    for (; *fmt != '\0'; fmt++) {
        char c = *fmt;

        pad = 0;
        mod = 0;
        if (c == '%') {
next:
            fmt++;
            switch (*fmt) {
            case '0':
                /* %0N / %0NN: zero padding to N columns (at most 31); the second character is
               read before the first is tested, as retail loads it in that branch's delay slot */
                digit1 = fmt[1] - '0';
                digit2 = fmt[2];
                if ((unsigned char)digit1 < 10) {
                    if ((unsigned int)(digit2 - '0') < 10) {
                        width = digit1 * 10 + (digit2 - '0');
                        fmt += 2;
                        if (width >= 32) {
                            width = 31;
                        }
                    } else {
                        width = digit1;
                        fmt++;
                    }

                    /* the end of the buffer goes through fill, so it is formed before width is
                   subtracted as in retail */
                    fill = &buf[31];
                    pad = fill - width;
                    if (width > 0) {
                        fill = pad;
                        do {
                            *fill++ = '0';
                        } while (--width > 0);
                    }
                }

                goto next;
            case 'l':
                mod = 'l';
                goto next;
            case 'h':
                mod = 'h';
                goto next;
            case 'o':
                if (mod == 'l') {
                    v = ARG(ap, unsigned long);
                } else if (mod == 'h') {
                    v = ARG(ap, unsigned short);
                } else {
                    v = ARG(ap, unsigned int);
                }

                p = &buf[31];
                *p = '\0';
                if (v == 0) {
                    *--p = '0';
                } else {
                    while (v != 0) {
                        *--p = ((unsigned long)v & 7) + '0';
                        v = (unsigned long)v >> 3;
                    }
                }

                if (pad != 0 && pad < p) {
                    p = pad;
                }

                while (*p != '\0') {
                    D_0035127C(*p++);
                }

                break;
            case 'x':
                if (mod == 'l') {
                    v = ARG(ap, unsigned long);
                } else if (mod == 'h') {
                    v = ARG(ap, unsigned short);
                } else {
                    v = ARG(ap, unsigned int);
                }

                p = &buf[31];
                *p = '\0';
                if (v == 0) {
                    *--p = '0';
                } else {
                    while (v != 0) {
                        unsigned long digit = (unsigned long)v & 0xF;

                        if (digit < 10) {
                            *--p = digit + '0';
                        } else {
                            *--p = digit + 'a' - 10;
                        }

                        v = (unsigned long)v >> 4;
                    }
                }

                if (pad != 0 && pad < p) {
                    p = pad;
                }

                while (*p != '\0') {
                    D_0035127C(*p++);
                }

                break;
            case 'd':
                if (mod == 'l') {
                    v = ARG(ap, long);
                } else if (mod == 'h') {
                    v = ARG(ap, short);
                } else {
                    v = ARG(ap, int);
                }

                p = &buf[31];
                *p = '\0';
                if (v == 0) {
                    *--p = '0';
                } else {
                    if (v < 0) {
                        v = -v;
                        D_0035127C('-');
                    }

                    while (v != 0) {
                        *--p = v % 10 + '0';
                        v /= 10;
                    }
                }

                if (pad != 0 && pad < p) {
                    p = pad;
                }

                while (*p != '\0') {
                    D_0035127C(*p++);
                }

                break;
            case 'u':
                if (mod == 'l') {
                    v = ARG(ap, unsigned long);
                } else if (mod == 'h') {
                    v = ARG(ap, unsigned short);
                } else {
                    v = ARG(ap, unsigned int);
                }

                p = &buf[31];
                *p = '\0';
                if (v == 0) {
                    *--p = '0';
                } else {
                    while (v != 0) {
                        *--p = (unsigned long)v % 10 + '0';
                        v = (unsigned long)v / 10;
                    }
                }

                if (pad != 0 && pad < p) {
                    p = pad;
                }

                while (*p != '\0') {
                    D_0035127C(*p++);
                }

                break;
            case 'e':
            case 'f':
                f = ARG(ap, float);
                if (f == 0.0f) {
                    D_0035127C('0');
                    break;
                }

                printfloat(f);
                break;
            case 's':
                s = ARG(ap, char *);
                if (*s == '\0') {
                    D_0035127C('(');
                    D_0035127C('n');
                    D_0035127C('u');
                    D_0035127C('l');
                    D_0035127C('l');
                    D_0035127C(')');
                } else {
                    p = s;
                    while (*p != '\0') {
                        D_0035127C(*p++);
                    }
                }

                break;
            case 'c':
                v = ARG(ap, char);
                D_0035127C(v);
                break;
            }
        } else {
            D_0035127C(c);
        }
    }
}
