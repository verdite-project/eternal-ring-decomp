#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/sound.h"

void ChargeOrbSpell_Init(Spell *spell) {
    SPELL_WORK(spell, SpellWorkFall)->move_speed = 25.0f;
    SPELL_WORK(spell, SpellWorkFall)->gravity = 1.0f;
    SPELL_WORK(spell, SpellWorkFall)->charge = 0.1f;
    spell->active_flag = 1;
    SPELL_WORK(spell, SpellWorkFall)->vel_y = 0.0f;
    spell->timer = 0xC8;
}

void ChargeOrbSpell_Update(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 tilt[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(tilt, 0, sizeof(tilt));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    tilt[3] = 1.0f;
    if (SPELL_WORK(spell, SpellWorkFall)->charge <= 0.0f) {
        spell->timer = 1;

        return;
    }

    if (1.0f <= SPELL_WORK(spell, SpellWorkFall)->charge) {
        if (spell->timer == 0xC8) {
            ring_act_set_xy_velocity(spell);
        }

        Spell_CalcPulseScale(spell, scale.vec);
        if (Spell_FallAndSpawnImpact(spell) != 0) {
            return;
        }
    } else {
        if (Spell_CenterOnOwnerBones(spell) != 0) {
            return;
        }

        scale.vec[0] = scale.vec[1] = scale.vec[2] = SPELL_WORK(spell, SpellWorkFall)->charge;
        if (game_frame_counter % 6 == 0) {
            sound_ops_a_play_se_3d(0x20A, 0x480040, spell->pos, 2560.0f);
        }
    }

    tilt[0] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    tilt[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    tilt[2] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    menu_spell_get_palette_color(color.vec, 7, 1.0f);
    effect_particle_params.life = 1;
    color.vec[3] = 48.0f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x1E, 0xA, spell->pos, tilt, scale.vec, color.vec);
    scale.vec[0] *= 1.75f;
    scale.vec[1] *= 1.75f;
    scale.vec[2] *= 1.75f;
    menu_spell_get_palette_color(color.vec, 7, 1.0f);
    effect_particle_params.life = 1;
    color.vec[3] = 160.0f;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    Particle_Spawn(0x20, 9, spell->pos, tilt, scale.vec, color.vec);
}
