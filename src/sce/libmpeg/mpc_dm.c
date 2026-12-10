#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

extern MCState _mbcont;

int _dmVector(void) {
    return _ipuVdec(3);
}
