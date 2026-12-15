#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"

void Spell_CalcPulseScale(Spell *spell, f32 *out_scale) {
    f32 scale;

    if (spell->timer < 0x1EU) {
        scale = (f32)spell->timer / 30.0f;
    } else {
        scale = sinf((f32)(game_frame_counter & 0x1F) * 0.03125f * TWO_PI) * 0.05f + 1.0f;
    }

    out_scale[0] = out_scale[1] = out_scale[2] = scale;
}

s32 Spell_FallAndSpawnImpact(Spell *spell) {
    f32 *pos;
    Spell *spawned;

    pos = spell->pos;
    Vector_Copy(effect_last_spawn_pos, pos);
    switch (effect_spell_state_funcs[2](spell)) {
    case 0:
        break;
    case 1:
        spell->timer = 1;

        return 1;
    case 2:
        spawned = effect_w29_b_spawn_spell(0x10, pos, spell->rot, spell->attack, spell->flags);
        spell->timer = 1;
        spawned->meta = spell->meta;

        return 1;
    }

    if (Spell_CheckHits(spell, 2, 1.0f) != 0) {
        spawned =
                effect_w29_b_spawn_spell(0x10, spell->pos, spell->rot, spell->attack, spell->flags);
        spell->timer = 1;
        spawned->meta = spell->meta;

        return 1;
    }

    return 0;
}

s32 Spell_CenterOnOwnerBones(Spell *spell) {
    f32 pos_a[4];
    f32 pos_b[4];
    f32 scale[4];
    f32 color[4];
    ActorCtrl *owner;
    f32 dist;
    s32 i;

    memset(pos_a, 0, sizeof(pos_a));
    pos_a[3] = 1.0f;
    memset(pos_b, 0, sizeof(pos_b));
    pos_b[3] = 1.0f;
    owner = spell->owner;
    if (owner == NULL || (owner->motion.fields.flags & 0x80)) {
        return 1;
    }

    if (game_frame_counter & 1) {
        Model_FindFirstMarkerPosition(owner->actor, 0x1A, pos_a);
        Model_FindFirstMarkerPosition(spell->owner->actor, 0x1D, pos_b);
    } else {
        Model_FindFirstMarkerPosition(owner->actor, 0x1D, pos_a);
        Model_FindFirstMarkerPosition(spell->owner->actor, 0x1A, pos_b);
    }

    dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.unk_00 = dist;
    if (dist < 30.0f) {
        effect_particle_extra.unk_04 = pos_a[0];
        effect_particle_extra.unk_08 = pos_a[1];
        effect_particle_extra.unk_0C = pos_a[2];
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.unk_08 = 1;
        effect_particle_params.unk_10 = 1;
        effect_particle_params.unk_14 = 0x64;
        effect_particle_params.unk_18 = 0;
        effect_particle_params.ctrl = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 3) = 0;
        for (i = 0; i < 2; i++) {
            memset(scale, 0, sizeof(scale));
            scale[3] = 1.0f;
            memset(color, 0, sizeof(color));
            color[3] = 128.0f;
            scale[1] = 0.5f;
            scale[0] = 0.5f;
            scale[2] = 0.1f;
            menu_spell_get_palette_color(color, 7, 1.0f);
            Particle_Spawn(0xB, 0x2B, pos_b, spell->rot, scale, color);
        }
    }

    spell->timer = 0xC9;
    spell->pos[0] = (pos_a[0] + pos_b[0]) * 0.5f;
    spell->pos[1] = (pos_a[1] + pos_b[1]) * 0.5f;
    spell->pos[2] = (pos_a[2] + pos_b[2]) * 0.5f;

    return 0;
}

void Spell_EmitSparkle(Spell *spell) {
    f32 pos[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    scale = D_00355C70;
    color = D_00355C80;
    pos[3] = 1.0f;
    if ((spell->sub_timer & 7) == 0) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.unk_10 = PI / 3.0f;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f + 0.75f;
        Vector_Copy(pos, spell->pos);
        pos[0] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[1] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[2] += 32.0f - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        menu_spell_get_palette_color(color.vec, 7, 0.25f);
        menu_spell_get_palette_color(effect_particle_extra.color, 7, 1.0f);
        Particle_Spawn(0x22, 0x10, pos, spell->rot, scale.vec, color.vec);
    }
}

s32 Spell_WanderToTarget(Spell *spell) {
    f32 target[4];
    f32 *pos;
    f32 *rot;
    f32 dist;
    f32 wander;
    f32 rot_x;
    f32 rot_y;

    pos = spell->pos;
    rot = spell->rot;
    memset(target, 0, sizeof(target));
    target[3] = 1.0f;
    target[0] = SPELL_WORK(spell, SpellWorkSeek)->target[0];
    target[1] = SPELL_WORK(spell, SpellWorkSeek)->target[1];
    target[2] = SPELL_WORK(spell, SpellWorkSeek)->target[2];
    Effect_TurnToward(pos, rot, target, PI);
    dist = Vec_Distance3D(target, pos);
    wander = dist * HALF_PI / SPELL_WORK(spell, SpellWorkSeek)->move_speed;
    if (spell->phase_timer != 0) {
        Vector_Copy(effect_last_spawn_pos, pos);
        if (Spell_CheckHits(spell, 2, SPELL_WORK(spell, SpellWorkSeek)->hit_scale) != 0) {
            effect_w29_b_spawn_spell(0x10, pos, rot, spell->attack, spell->flags)->meta =
                    spell->meta;

            return 1;
        }
    }

    if (dist < SPELL_WORK(spell, SpellWorkSeek)->arrive_dist * 64.0f) {
        return 1;
    }

    if (spell->sub_timer > SPELL_WORK(spell, SpellWorkSeek)->seek_frames &&
            SPELL_WORK(spell, SpellWorkSeek)->seek_frames != 0) {
        return 1;
    }

    rot_x = spell->rot[0] + (wander * 0.5f - wander * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
    spell->rot[0] = rot_x;
    rot_x -= (rot_x > PI) ? TWO_PI : ((rot_x < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = rot_x;
    rot_y = spell->rot[1] + (wander * 0.5f - wander * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)));
    spell->rot[1] = rot_y;
    rot_y -= (rot_y > PI) ? TWO_PI : ((rot_y < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = rot_y;

    return 0;
}
