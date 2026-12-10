/* libmpeg.a(init.o): extension error stubs. */
#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/stdio.h"
#include <libipu.h>

void _sequenceScalableExtension(void) {
    _Error("_sequenceScalableExtension() is not implemented");
}

void _unknown_extension(void) {
    _Error("Unknown Extension");
}

void _pictureSpatialScalableExtension(void) {
    _Error("_pictureSpatialScalableExtension is not supported");
}

void _pictureTemporalScalableExtension(void) {
    _Error("_pictureTemporalScalableExtension is not supported");
}
