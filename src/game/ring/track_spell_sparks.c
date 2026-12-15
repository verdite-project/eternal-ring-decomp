#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"

void TrackSpell_EmitOrbitSparks(Spell *spell) {
    EffectIntQuad kinds = track_spark_kinds;
    f32 dir[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    u32 timer;
    Spell *target;
    f32 fade;
    f32 low;
    f32 limit;
    f32 prev;
    f32 radius;
    s32 i;

    memset(dir, 0, sizeof(dir));
    dir[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    timer = spell->timer;
    target = SPELL_AS(spell, SpellTargetSpell)->target_spell;
    scale = D_00355CF0;
    color = D_00355D50;
    rot[3] = 1.0f;
    if (timer < 60) {
        fade = (f32)timer / 60.0f;
    } else if (timer > 720) {
        fade = (f32)(780 - timer) / 60.0f;
    } else {
        fade = 1.0f;
    }

    if (target != NULL) {
        limit = Vec_Distance3D(spell->pos, target->pos);
        limit = (limit > 256.0f) ? 256.0f : 0.0f;
    } else {
        limit = 1024.0f;
    }

    prev = SPELL_WORK(spell, SpellWorkMove)->radius;
    radius = prev + 64.0f;
    if (!(radius < limit)) {
        low = prev - 64.0f;
        radius = (limit < low) ? low : limit;
    }

    SPELL_WORK(spell, SpellWorkMove)->radius = radius;
    fade = fade * ((1024.0 - SPELL_WORK(spell, SpellWorkMove)->radius) * 3.0 / 1024.0 + 1.0);
    if (prev > 0.0f && SPELL_WORK(spell, SpellWorkMove)->radius == 0.0f) {
        sound_ops_a_play_se_3d(0x20B, 0x3C006C, spell->pos, 2560.0f);
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(scale.vec, scale.vec, fade);
    for (i = 0; i < 4; i++) {
        rot[0] = rot[1] = 0.0f;
        rot[2] = (f32)i * 0.5f * PI + (f32)(game_frame_counter & 0x7F) * TWO_PI * 0.0078125f;
        rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
        player_spell_rotate_dir_a(dir, rot[2]);
        Vector_Scale(dir, dir, SPELL_WORK(spell, SpellWorkMove)->radius / 12.0f);
        Vector_Add(dir, dir, spell->pos);
        rot[2] += PI / 4.0f;
        rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
        /* Retail keeps the remainder even for one pass through the four kinds. */
        Particle_Spawn(kinds.v[i % 4], 9, dir, rot, &scale, &color);
    }
}
