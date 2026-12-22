#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/ui.h"

void func_001B7358(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356020;
    color = D_003560D0;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    ui_panel_a_step_flame_orb(spell);
    Spell_CheckHits(spell, 2, 1.0f);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = SPELL_WORK(spell, SpellWorkDrift)->scale += 0.1f;
    rot[2] = PI - (f32)(spell->timer % 20) / 20.0f * TWO_PI;
    menu_spell_get_palette_color(color.vec, 1, 1.0f);
    Particle_Spawn(0xC, 9, spell->pos, rot, scale.vec, color.vec);
}
