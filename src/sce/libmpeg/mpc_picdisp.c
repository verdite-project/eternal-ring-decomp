#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _pictureDisplayExtension(void) {
    int n;
    int i;

    if (_progressive_sequence != 0) {
        if (_repeat_first_field != 0) {
            if (_top_field_first != 0) {
                n = 3;
            } else {
                n = 2;
            }
        } else {
            n = 1;
        }
    } else if (_picture_structure != 3) {
        n = 1;
    } else if (_repeat_first_field != 0) {
        n = 3;
    } else {
        n = 2;
    }

    for (i = 0; i < n; i++) {
        _frame_center_horizontal_offset[i] = _nextBit(16);
        _nextBit(1);
        _frame_center_vertical_offset[i] = _nextBit(16);
        _nextBit(1);
    }
}
