#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"

void OrbSpell_SpawnRing(Spell *spell) {
    EffectIntQuad kinds = D_00355D60;
    EffectIntQuad palettes = D_00355D70;
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 glow_size;
    Vec4 color;
    Vec4 glow_color;
    ActorCtrl *target;
    f32 *center;
    u32 timer;
    f32 fade;
    s32 i;

    fade = 1.0f;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    timer = spell->timer;
    target = spell->target;
    size = D_00355CF0;
    glow_size = effect_scale_one_vec4;
    color = D_00355D50;
    glow_color = D_00355D50;
    if (timer < 60) {
        fade = (f32)timer / 60.0f;
    } else if (timer > 0x2D0) {
        fade = (f32)(0x30C - timer) / 60.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(size.vec, size.vec, fade);
    Vector_Scale(color.vec, color.vec, fade);
    center = spell->pos;
    for (i = 0; i < 5; i++) {
        rot[0] = rot[1] = 0.0f;
        rot[2] = (f32)i * 0.5f * PI + (f32)(game_frame_counter & 0x7F) * TWO_PI * 0.0078125f;
        rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
        player_spell_rotate_dir_b(pos, rot[2]);
        Vector_Scale(pos, pos, SPELL_WORK(spell, SpellWorkTimed)->radius);
        Vector_Add(pos, pos, center);
        if (i != 0) {
            rot[2] += PI / 4.0f;
            rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);
            Particle_Spawn(kinds.v[i % 4], 9, pos, rot, size.vec, color.vec);
            if (target != NULL && spell->timer - 60 < 0x1E1) {
                effect_particle_params.life = 1;
                effect_particle_params.fade = 0;
                effect_particle_params.ctrl = 0;
                menu_spell_get_palette_color(glow_color.vec, palettes.v[i % 4],
                        (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f + 0.5f);
                Particle_Spawn(0x22, 9, pos, rot, glow_size.vec, glow_color.vec);
                OrbSpell_EmitBeam(pos, effect_last_spawn_pos);
            }
        }

        Vector_Copy(effect_last_spawn_pos, pos);
    }
}
