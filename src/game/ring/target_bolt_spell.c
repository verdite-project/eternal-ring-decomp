#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ring.h"

void TargetBoltSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00355DE0;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = Spell_CheckHits(spell, 2, 1.0f / 24.0f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x200:
            Spell_EmitFloorSpray(spell);
            Spell_EmitStarBurst(spell);
            sound_ops_a_play_se_3d(5, 0x3A0080, spell->pos, 2560.0f);
            break;
        case 0x100:
            Spell_EmitFloorSpin(spell);
            spell->timer = 1;
            break;
        }
    } else if (spell->timer == 1) {
        player_w35_b_emit_scatter_spark(spell);
    } else {
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;
        scale.vec[2] = 0.3f;
        scale.vec[1] = 0.3f;
        scale.vec[0] = 0.3f;
        menu_spell_get_palette_color(color.vec, 4, 1.0f);
        Particle_Spawn(0x74, 0xA, spell->pos, spell->rot, &scale, &color);
    }
}
