/* Spell emitter flight and particle spawner (0x001B4ED0 - 0x001B500B). */
#include "common.h"
#include "ui/ui_w32_h.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/enemy.h"
#include "game/math.h"

void ui_w32_h_spell_fly(UiW32HSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    Vec4 scale;
    Vec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = D_00356020;
    color = D_00356030;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 1.0f) != 0) {
        spell->timer = 2;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x209, 0x430050, spell->pos, 2560.0f);

        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile UiW32HParticleFlags *)&effect_particle_params.ctrl)->flag_18 = 1;
    Particle_Spawn(0x9F, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}
