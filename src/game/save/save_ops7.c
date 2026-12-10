/* Movie thread yield helper. */
#include "common.h"
#include "gfx/movie.h"
#include "sdk/eekernel.h"
#include "game/save.h"

void Movie_Yield(void) {
    RotateThreadReadyQueue(0);
}
