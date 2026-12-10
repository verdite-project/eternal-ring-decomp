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
#include "sdk/string.h"

void GlowPillarSpell_FadeIn(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    f32 bright;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    bright = (0xF0 - spell->timer) * 128.0f / 240.0f;
    scale.vec[1] = 1.0f;
    color.vec[0] = color.vec[1] = color.vec[2] = bright;
    Vector_Copy(pos, spell->pos);
    pos[1] = -1.0f;
    Particle_Spawn(0x2C, 0xA, pos, rot, scale.vec, color.vec);
    if (spell->timer == 1) {
        spell->timer = 0x208;
        SPELL_WORK(spell, SpellWorkScale)->scale = 0.0f;
        spell->state++;
    }
}
