/* Player spell projectile tracking update and camera-relative rotation. */
#include "common.h"
#include "player/player_act.h"

extern void player_w48_g_reflect_target_spell(SpellProjectile *spell);
extern SpellProjectile *func_00193020(SpellProjectile *self, s32 team);
extern void ring_cast_e_orbit_follow_a(SpellProjectile *spell, s32 param);
extern void func_0019F440(SpellProjectile *spell);
extern s32 func_0019F898(void);

void player_spell_track_update(SpellProjectile *spell) {
    u32 team;
    s32 step_result;
    s32 next_team;
    SpellOwnerCtrl *owner;

    team = (spell->flags & 0x300) >> 8;
    step_result = func_0019F898();
    ring_cast_e_orbit_follow_a(spell, step_result);
    if (step_result == 2) {
        player_w48_g_reflect_target_spell(spell);
    }
    func_0019F440(spell);
    switch (team) {
        case 1:
            next_team = 2;
            spell->target.proj = func_00193020(spell, next_team);
            break;
        case 2:
            owner = spell->owner;
            if (owner == NULL) {
                spell->active = 0;
            } else if ((owner->flags & 0x80) != 0) {
                spell->active = 0;
            } else {
                next_team = 1;
                spell->target.proj = func_00193020(spell, next_team);
            }
            break;
    }
}

void player_spell_rotate_dir_a(f32 *vec, f32 angle) {
    sceVu0FMATRIX inv_mat;
    s32 table_idx;

    table_idx = (s32)((angle * 4096.0f) / D_0035A958) & 0xFFF;
    vec[0] = sin_cos_table[table_idx + 0x400];
    vec[1] = sin_cos_table[table_idx];
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    sceVu0InversMatrix(inv_mat, D_001FF180);
    Vector_ApplyMatrix(vec, inv_mat, vec);
}
