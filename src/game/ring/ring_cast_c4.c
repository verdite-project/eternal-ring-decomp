/* Ring cast target and position floor-snapping helpers (0x001A65F0 - 0x001A66D4). */
#include "common.h"
#include "ring/ring_cast_c.h"
#include "sdk/string.h"
#include "game/ring.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"

s32 ring_cast_c_snap_target_floor(Spell *spell, f32 dist) {
    ActorCtrl *target_actor;
    f32 *spell_pos;

    (void)dist;
    target_actor = spell->target;
    if (target_actor == NULL) {
        return -1;
    }

    spell_pos = spell->pos;
    Vector_Copy(spell_pos, target_actor->actor->pos);
    ring_cast_c_snap_pos_floor(spell_pos);

    return 0;
}

void ring_cast_c_snap_pos_floor(f32 *pos) {
    f32 probe[4];
    f32 hit_y;

    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    Vector_Copy(probe, pos);
    probe[1] -= 50.0f;
    if (effect_w29_b_check_floor(probe, &hit_y) != 0) {
        pos[1] = player_eye_height_offset[0] - 2.0f;
    } else {
        pos[1] = hit_y - 2.0f;
    }
}
