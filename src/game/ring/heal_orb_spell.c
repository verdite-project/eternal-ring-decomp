#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/sound.h"
#include "game/ring.h"

void HealOrbSpell_Sparkle(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;
    s32 index;
    f32 zero;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 60) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    if (game_frame_counter % 60 == 0) {
        menu_spell_clear_extra(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    hit = Spell_CheckHits(spell, 4, 0.0f);
    if (hit != 0 && (hit & 0x201)) {
        sound_ops_a_play_se_3d(0x207, 0x48006C, spell->pos, 2560.0f);
    }

    if (!(spell->timer & 3)) {
        index = rand() % 6;
        effect_particle_extra.unk_10 = 0.0f;
        zero = effect_particle_extra.unk_10;
        effect_particle_params.life = 30;
        effect_particle_params.fade = 10;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[2] = 128.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 160.0f;
        color.vec[2] = zero;
        color.vec[1] = zero;
        color.vec[0] = zero;
        Vector_Copy(pos, spell->pos);
        pos[0] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[1] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        pos[2] -= 32.0f - (rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f;
        scale.vec[0] = zero;
        scale.vec[1] = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 2.0f;
        effect_particle_extra.color[0] = D_0034BFB0[index].vec[0];
        effect_particle_extra.color[1] = D_0034BFB0[index].vec[1];
        effect_particle_extra.color[2] = D_0034BFB0[index].vec[2];
        Particle_Spawn(0xC, 0x10, pos, spell->rot, &scale, &color);
    }
}
