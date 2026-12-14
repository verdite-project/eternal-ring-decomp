/* R5900 (EE core) data cache hints. */
#ifndef EE_CACHE_H
#define EE_CACHE_H

/* Prefetches the cache line holding *addr (pref hint, offset(base)); hint 0 is the only one the
   R5900 implements. The one inline asm allowed outside VU0 code so far (AGENTS.md rule 23). */
#define EE_PREFETCH(hint, addr) __asm__("pref %1, %0" : : "m"(*(const u8 *)(addr)), "i"(hint))

#endif
