/* Spell projectile 3D, ground-following, and ballistic movement helpers. */
#include "common.h"
#include "item/item_menu.h"
#include "game/item.h"
#include "game/collision.h"
#include "actor.h"

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);

s32 menu_spell_move_3d(Spell *spell) {
    s32 yaw_idx;
    s32 pitch_idx;

    yaw_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    pitch_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= spell->meta->speed * sin_cos_table[yaw_idx + 0x400] * sin_cos_table[pitch_idx];
    spell->pos[1] -= spell->meta->speed * sin_cos_table[yaw_idx];
    spell->pos[2] -=
            spell->meta->speed * sin_cos_table[yaw_idx + 0x400] * sin_cos_table[pitch_idx + 0x400];
    if (SPELL_FLAGS_HI(spell) & 1) {
        func_0017C3D8(spell);

        return 0;
    }

    return 0;
}

s32 menu_spell_move_ground(Spell *spell) {
    f32 out_y;
    s32 angle_idx;

    angle_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= spell->meta->speed * sin_cos_table[angle_idx];
    spell->pos[2] -= spell->meta->speed * sin_cos_table[angle_idx + 0x400];
    spell->pos[1] -= 50.0f;
    if (func_00121438(spell->pos, &out_y) == 2) {
        return 1;
    }

    spell->pos[1] = out_y;
    if (SPELL_FLAGS_HI(spell) & 1) {
        func_0017C3D8(spell);
    }

    return 0;
}

s32 menu_spell_move_gravity(Spell *spell) {
    f32 out_y;
    s32 angle_idx;
    s32 hit;

    angle_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= SPELL_WORK(spell, SpellWorkFall)->move_speed * sin_cos_table[angle_idx];
    spell->pos[2] -=
            SPELL_WORK(spell, SpellWorkFall)->move_speed * sin_cos_table[angle_idx + 0x400];
    hit = effect_w29_b_check_floor(spell->pos, (s32 *)&out_y);
    SPELL_WORK(spell, SpellWorkFall)->vel_y += SPELL_WORK(spell, SpellWorkFall)->gravity * 0.294f;
    spell->pos[1] += SPELL_WORK(spell, SpellWorkFall)->vel_y;
    if (out_y <= spell->pos[1] && hit == 0) {
        spell->pos[1] = out_y;

        return 2;
    }

    if (hit != 0 && spell->pos[1] >= 5120.0f) {
        return 1;
    }

    return 0;
}

void menu_spell_noop_a(void) {}
