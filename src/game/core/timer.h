/* EE timer setup and EE timer 0 tick counter. */
#ifndef ER_CORE_TIMER_H
#define ER_CORE_TIMER_H

#include "common.h"

/* Programs EE timer `timer` with `mode` and `compare`; timers 0 and 1 register `handler` on INTC. */
/* Timer 0 overflow interrupt handler: increments timer_overflow_count and clears EQUF. */
/* Resets the timer 0 overflow count and hardware counter register. */

extern int timer_overflow_count;
#endif
