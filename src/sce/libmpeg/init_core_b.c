/* libmpeg.a(init.o): extension error stubs. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>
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
