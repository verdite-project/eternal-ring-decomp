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
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void RankSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x65;
        spell->max_timer = 0x65;
        spell->state = 1;
    }
}

void RankSpell_Fly(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    s32 hit;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00356040;
    color = D_003560A0;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.0f);
    if (hit != 0) {
        target = spell->target;
        switch (hit) {
        case 0x200:
            effect_w29_b_max_actor_rank(target, 0x258);
        case 1:
            sound_ops_a_play_se_3d(0x205, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x3D;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        case 0x100:
            break;
        }
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        rot[0] = PI - (f32)(game_frame_counter & 0x3F) * TWO_PI / 64.0f;
        rot[1] = 0.0f;
        rot[2] = 0.0f;
        Particle_Spawn(0x1C, 0xA, spell->pos, rot, scale.vec, color.vec);
        rot[0] = 0.0f;
        menu_spell_get_palette_color(color.vec, 4, 1.5f);
        Particle_Spawn(0x22, 9, spell->pos, rot, scale.vec, color.vec);
        Particle_Spawn(0x22, 9, spell->pos, rot, scale.vec, color.vec);
    }
}

INCLUDE_ASM(func_001AE7A0);
