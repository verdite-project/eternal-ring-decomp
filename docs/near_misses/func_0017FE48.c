/*
 * func_0017FE48 (0x17FE48): near 7.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0017FE48.headers.diff.
 */
/* Spell 5, the fan spell's bolt: flies on, and on a hit that strikes an actor starts spell 6 at
   the actor; in flight it draws its trail and a pulsing glow. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void func_0017FE48(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ModelInstance *actor;
    ActorCtrl *target;
    s32 hit;
    f32 size;
    f32 zero;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    rot[3] = 1.0f;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (spell->timer < 3) {
        return;
    }

    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 1.0f);
    if (hit != 0) {
        spell->timer = 1;
        target = spell->target;
        if ((hit & 0x200) && target != NULL) {
            actor = target->actor;
            effect_particle_extra.unk_00 = actor->height;
            effect_w29_b_spawn_spell(6, actor->pos, actor->rot, spell->kind, spell->flags)->meta = spell->meta;
        }
    } else {
        zero = 0.0f;
        effect_particle_params.life = 0x10;
        effect_particle_extra.color[2] = 127.0f;
        effect_particle_params.fade = 0xF;
        effect_particle_extra.unk_08 = zero;
        effect_particle_extra.unk_04 = zero;
        effect_particle_extra.unk_00 = zero;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = zero;
        effect_particle_extra.color[1] = 16.0f;
        color.vec[0] = 16.0f;
        color.vec[2] = 96.0f;
        color.vec[1] = 64.0f;
        Vector_Copy(rot, spell->rot);
        scale.vec[1] = 1.0f;
        scale.vec[0] = 1.0f;
        rot[0] = -rot[0];
        Particle_Spawn(0xB, 0x15, spell->pos, rot, scale.vec, color.vec);
        effect_particle_params.ctrl = 0;
        color.vec[0] = 64.0f;
        color.vec[1] = 128.0f;
        color.vec[2] = 160.0f;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 1;
        effect_particle_extra.unk_04 = zero;
        effect_particle_extra.unk_08 = zero;
        effect_particle_extra.unk_0C = zero;
        size = (sinf((f32)(game_frame_counter & 0xF) * 0.0625f * TWO_PI + -PI) + 2.0f) * 0.25f + 1.0f;
        scale.vec[0] = scale.vec[1] = scale.vec[2] = size;
        Particle_Spawn(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
        if (SPELL_AS(spell, SpellWorkFanBolt)->ring.bits.armed == 1 && SPELL_AS(spell, SpellWorkFanBolt)->ring.bits.drawn == 0) {
            effect_particle_params.life = 0x12;
            effect_particle_params.fade = 9;
            effect_particle_params.ctrl = 0;
            SPELL_AS(spell, SpellWorkFanBolt)->ring.word |= 0x80;
            effect_particle_extra.color[1] = 160.0f;
            scale.vec[1] = 3.0f;
            effect_particle_extra.unk_10 = 0.0f;
            effect_particle_extra.color[0] = 64.0f;
            effect_particle_extra.color[2] = 192.0f;
            scale.vec[0] = 0.0f;
            color.vec[0] = 0.0f;
            color.vec[1] = 64.0f;
            color.vec[2] = 64.0f;
            Particle_Spawn(0x17, 0x10, spell->pos, spell->rot, scale.vec, color.vec);
        }
    }
}
