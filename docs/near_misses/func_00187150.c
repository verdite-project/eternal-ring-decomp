/*
 * func_00187150 (0x187150): near 32 of 315.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"


void func_00187150(Spell *spell) {
    f32 rot[4];
    f32 pos_a[4];
    f32 pos_b[4];
    Vec4 scale;
    ActorCtrl *target;
    f32 radius;
    f32 center_y;
    f32 alpha;
    s32 i;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(pos_a, 0, sizeof(pos_a));
    pos_a[3] = 1.0f;
    memset(pos_b, 0, sizeof(pos_b));
    pos_b[3] = 1.0f;
    target = spell->target;
    scale = effect_scale_one_vec4;
    effect_w33_c_follow_target_center(spell);
    rot[0] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[1] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    rot[2] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    if (spell->timer > 0x96) {
        if (target == NULL) {
            spell->timer = 0x1E;
            return;
        }

        center_y = target->actor->pos[1] - target->actor->height * 0.5f;
        spell->pos[0] += (target->actor->pos[0] - spell->pos[0]) / (f32)(spell->timer - 0x96);
        spell->pos[1] += (center_y - spell->pos[1]) / (f32)(spell->timer - 0x96);
        spell->pos[2] += (target->actor->pos[2] - spell->pos[2]) / (f32)(spell->timer - 0x96);
        radius = (f32)(spell->timer - 0x96) * 32.0f / 60.0f;
        scale.vec[0] = (SPELL_WORK(spell, SpellWorkEmit)->radius_scale - 0.5f) * 4.0f *
                               ((f32)(0xD2 - spell->timer) / 60.0f) +
                       2.0f;
        scale.vec[1] = (f32)(spell->timer - 0x96) / 60.0f * 0.875f;
        alpha = 128.0f - (f32)(0xD2 - spell->timer) * 112.0f / 60.0f;
        Spell_OrbitPointPair(spell, pos_a, pos_b, radius);
        func_0019D380(pos_a, rot, scale.vec, alpha);
        func_0019D380(pos_b, rot, scale.vec, alpha);
    } else if (spell->timer < 0x1E) {
        spell->timer = 0x3D;
        spell->state = 3;
    } else {
        scale.vec[0] = SPELL_WORK(spell, SpellWorkEmit)->radius_scale * 4.0f;
        scale.vec[1] = 0.0f;
        func_0019D380(spell->pos, rot, scale.vec, 32.0f);
        func_0019D380(spell->pos, rot, scale.vec, 32.0f);
        for (i = 0; i < 3; i++) {
            ring_act_spawn_random_arc(spell, SPELL_WORK(spell, SpellWorkEmit)->radius_scale);
        }
        if (rand() % 100 > 80) {
            sound_ops_a_play_se_3d(0x20A, 0x3C0040, spell->pos, 2560.0f);
        }
    }
}
INCLUDE_ASM(func_00187640);
INCLUDE_ASM(func_00187BD8);
