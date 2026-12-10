#include "common.h"
#include "game/core.h"
#include "game/enemy.h"
#include "game/math.h"

void *Shockwave_Spawn(s32 type, f32 *pos, f32 *dir, s32 duration, f32 strength, f32 radius) {
    ShockwaveEffect *wave;
    s32 i;

    wave = D_00205B70;
    for (i = 0; i < 32; i++, wave++) {
        if (wave->active_id == 0) {
            break;
        }
    }

    if (i >= 32) {
        return NULL;
    }

    /* retail called it with no prototype in scope, so as returning int */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(wave, 0x10);
    wave->type = type;
    wave->active_id = i + 1;
    Vector_Copy(wave->pos, pos);
    Vector_Copy(wave->dir, dir);
    wave->strength = strength;
    wave->radius = radius;
    wave->timer = duration;
    D_003306D8[wave->type](wave);

    return wave;
}
