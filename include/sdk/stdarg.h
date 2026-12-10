/* Varargs as the game's EE code walks them: a plain pointer into the register save area the
   EABI spills the unnamed integer arguments to. */
#ifndef SDK_STDARG_H
#define SDK_STDARG_H

/* ee-gcc's __builtin_next_arg (the address after the last named argument); a stand-in so that
   a modern compiler can parse the code. The retail compiler never sees it. */
#ifndef __R5900
#define __builtin_next_arg(arg) ((char *)&(arg) + sizeof(arg))
#endif

typedef char *va_list;

#define va_start(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 0x38)
#define va_arg(ap, type) (*(type *)((ap += 8) - 8))
#endif
