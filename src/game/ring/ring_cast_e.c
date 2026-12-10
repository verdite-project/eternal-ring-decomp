/* Ring ground height snapping and target scale helpers. */
#include "common.h"
#include "ring/ring_cast_e.h"
#include "sdk/string.h"
#include "actor.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/effect.h"

void ring_cast_e_snap_ground_pos(Spell *spell, f32 *pos) {
    f32 hit_y;

    if (effect_w29_b_check_floor(pos, &hit_y) != 0) {
        pos[1] = player_eye_height_offset[0];
    } else {
        pos[1] = hit_y;
    }

    pos[1] += 125.0f;
    Vector_Copy(spell->pos, pos);
    spell->pos[1] -= 1536.0f;
}

s32 ring_cast_e_check_ground_hit(Spell *spell) {
    f32 check_pos[4];
    f32 hit_y;

    memset(check_pos, 0, sizeof(check_pos));
    check_pos[3] = 1.0f;
    Vector_Copy(check_pos, spell->pos);
    check_pos[1] -= 192.0f;
    if (effect_w29_b_check_floor(check_pos, &hit_y) == 0) {
        spell->pos[1] = hit_y - 5.0f;

        return 0;
    }

    return 1;
}

f32 ring_cast_e_get_target_scale(Spell *spell) {
    RingCastETarget *target_slot;
    ModelInstance *actor;
    f32 size;

    target_slot = SPELL_AS(spell, SpellTargetAny)->target_any;
    if (target_slot == NULL) {
        return 1.0f;
    }

    actor = target_slot->actor;
    if (actor->height > 0.0f) {
        size = actor->height * 0.5f;
    } else {
        size = actor->radius;
    }

    return size / 25.0f;
}
