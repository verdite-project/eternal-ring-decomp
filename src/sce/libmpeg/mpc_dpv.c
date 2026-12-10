#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

void _dualPrimeVector(int *DMV, int *dmvector, int mvx, int mvy) {
    if (_picture_structure == 3) {
        if (_top_field_first) {
            DMV[0] = ((mvx > 0 ? mvx + 1 : mvx) >> 1) + dmvector[0];
            DMV[1] = ((mvy > 0 ? mvy + 1 : mvy) >> 1) + dmvector[1] - 1;
            DMV[2] = ((mvx * 3 + (mvx > 0 ? 1 : 0)) >> 1) + dmvector[0];
            DMV[3] = ((mvy * 3 + (mvy > 0 ? 1 : 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0] = ((mvx * 3 + (mvx > 0 ? 1 : 0)) >> 1) + dmvector[0];
            DMV[1] = ((mvy * 3 + (mvy > 0 ? 1 : 0)) >> 1) + dmvector[1] - 1;
            DMV[2] = ((mvx > 0 ? mvx + 1 : mvx) >> 1) + dmvector[0];
            DMV[3] = ((mvy > 0 ? mvy + 1 : mvy) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0] = ((mvx > 0 ? mvx + 1 : mvx) >> 1) + dmvector[0];
        DMV[1] = ((mvy > 0 ? mvy + 1 : mvy) >> 1) + dmvector[1];
        if (_picture_structure == 1) {
            DMV[1]--;
        } else {
            DMV[1]++;
        }
    }
}
