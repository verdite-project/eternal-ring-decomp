/* Player spell direction rotation helper. */
#include "common.h"
#include "player/player_act.h"
#include "game/player.h"
#include "game/math.h"

void player_spell_rotate_dir_b(f32 *vec, f32 angle) {
    sceVu0FMATRIX inv_mat;
    s32 table_idx;

    table_idx = (s32)((angle * 4096.0f) / TWO_PI) & 0xFFF;
    vec[0] = sin_cos_table[table_idx + 0x400];
    vec[1] = sin_cos_table[table_idx];
    vec[2] = 0.0f;
    vec[3] = 0.0f;
    sceVu0InversMatrix(inv_mat, D_001FF180);
    Vector_ApplyMatrix(vec, inv_mat, vec);
}
