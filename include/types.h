/* Base integer and float types. */
#ifndef TYPES_H
#define TYPES_H

/* 1 when compiling for the PS2's EE (ee-gcc defines __R5900), 0 for any other target. Code
   tests it as a constant, not with #if, so both sides compile everywhere. */
#if defined(__R5900)
#define PLATFORM_PS2 1
#else
#define PLATFORM_PS2 0
#endif

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

/* ee-gcc 2.9 does not define __SIZEOF_LONG__; long is 64-bit on the EE and LP64 hosts */
#if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ == 4
typedef long long s64;
typedef unsigned long long u64;
#else
typedef long s64;
typedef unsigned long u64;
#endif

typedef float f32;
typedef double f64;
typedef u32 Uint128 __attribute__((mode(TI))); /* a 128-bit integer, moved with one lq/sq */

/* An integer that holds a pointer: 32 bits on the EE, pointer-sized elsewhere. */
#if PLATFORM_PS2
typedef s32 sptr;
typedef u32 uptr;
#else
typedef __INTPTR_TYPE__ sptr;
typedef __UINTPTR_TYPE__ uptr;
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif
