/* Ring cast target placement, ground snap, and rear offset helpers (part 2: 0x0019E1D0 - 0x0019E870). */
#include "common.h"
#include "ring/ring_cast_f.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "particle.h"

void ring_cast_f_place_target_a(Spell *spell, f32 *out_pos, f32 dist) {
    ActorCtrl *target_slot;
    ModelInstance *actor;
    f32 xz_dist;
    f32 zero;

    target_slot = spell->target;
    if (target_slot == NULL) {
        out_pos[0] = (game_camera.pos[0] - 1024.0f) +
                     (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        out_pos[1] = game_camera.pos[1];
        out_pos[2] = (game_camera.pos[2] - 1024.0f) +
                     (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        ring_cast_f_snap_to_ground_a(spell, out_pos);
    } else if (dist < 1024.0f) {
        Vector_Copy(out_pos, target_slot->actor->pos);
        Vector_Copy(spell->pos, target_slot->actor->pos);
        out_pos[1] += 125.0f;
        spell->pos[1] = (spell->pos[1] + 125.0f) - 1536.0f;
    } else {
        xz_dist = Vec_DistanceXZ(target_slot->actor->pos, game_camera.pos);
        actor = target_slot->actor;
        out_pos[0] =
                game_camera.pos[0] + ((actor->pos[0] - game_camera.pos[0]) * 1024.0f) / xz_dist;
        out_pos[1] = actor->pos[1];
        out_pos[2] =
                game_camera.pos[2] + ((actor->pos[2] - game_camera.pos[2]) * 1024.0f) / xz_dist;
        ring_cast_f_snap_to_ground_a(spell, out_pos);
    }

    zero = 0.0f;
    spell->rot[2] = zero;
    spell->rot[0] = -HALF_PI;
    spell->rot[1] = zero;
}

void ring_cast_f_snap_to_ground_a(Spell *spell, f32 *out_pos) {
    f32 ground_y;

    if (effect_w29_b_check_floor(out_pos, &ground_y) != 0) {
        out_pos[1] = player_eye_height_offset[0];
    } else {
        out_pos[1] = ground_y;
    }

    out_pos[1] += 125.0f;
    Vector_Copy(spell->pos, out_pos);
    spell->pos[1] -= 1536.0f;
}

void ring_cast_f_calc_rear_offset(Spell *spell, f32 *out_pos) {
    sceVu0FMATRIX inv_mat;
    sceVu0FMATRIX rot_mat;
    f32 offset[4];
    s32 roll_idx;

    memset(offset, 0, sizeof(offset));
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    roll_idx = (s32)((spell->rot[2] * 4096.0f) / TWO_PI) & 0xFFF;
    offset[1] = sin_cos_table[roll_idx];
    offset[0] = sin_cos_table[roll_idx + 0x400];
    sceVu0RotMatrixY(rot_mat, identity_matrix, -spell->rot[1]);
    sceVu0RotMatrixX(rot_mat, rot_mat, spell->rot[0]);
    sceVu0RotMatrixZ(rot_mat, rot_mat, 0.0f);
    sceVu0InversMatrix(inv_mat, rot_mat);
    Vector_ApplyMatrix(offset, inv_mat, offset);
    Vector_Normalize(offset, offset);
    out_pos[0] = spell->pos[0] - offset[0] * 64.0f;
    out_pos[1] = spell->pos[1] - offset[1] * 64.0f;
    out_pos[2] = spell->pos[2] - offset[2] * 64.0f;
}

/* the same body, inlined by retail into func_0019E590 */
static inline void ring_cast_f_calc_rear_offsetInline(Spell *spell, f32 *out_pos) {
    sceVu0FMATRIX inv_mat;
    sceVu0FMATRIX rot_mat;
    f32 offset[4];
    s32 roll_idx;

    memset(offset, 0, sizeof(offset));
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    roll_idx = (s32)((spell->rot[2] * 4096.0f) / TWO_PI) & 0xFFF;
    offset[1] = sin_cos_table[roll_idx];
    offset[0] = sin_cos_table[roll_idx + 0x400];
    sceVu0RotMatrixY(rot_mat, identity_matrix, -spell->rot[1]);
    sceVu0RotMatrixX(rot_mat, rot_mat, spell->rot[0]);
    sceVu0RotMatrixZ(rot_mat, rot_mat, 0.0f);
    sceVu0InversMatrix(inv_mat, rot_mat);
    Vector_ApplyMatrix(offset, inv_mat, offset);
    Vector_Normalize(offset, offset);
    out_pos[0] = spell->pos[0] - offset[0] * 64.0f;
    out_pos[1] = spell->pos[1] - offset[1] * 64.0f;
    out_pos[2] = spell->pos[2] - offset[2] * 64.0f;
}

void func_0019E590(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    Vec4 size;
    Vec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    size = effect_scale_one_vec4;
    color = effect_color_32_vec4;
    ring_cast_f_calc_rear_offsetInline(spell, pos);
    rot[0] = spell->rot[0] + HALF_PI;
    rot[1] = spell->rot[1];
    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 6;
    rot[2] = 0.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = 0.0f;
    effect_particle_extra.unk_0C = 0.0f;
    effect_particle_extra.color[0] = effect_particle_extra.color[1] =
            effect_particle_extra.color[2] = 127.0f;
    size.vec[0] = 0.0f;
    size.vec[1] = 4.0f;
    Particle_Spawn(0x39, 0x12, pos, rot, size.vec, color.vec);
    if (!(game_frame_counter & 7)) {
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        rot[0] = spell->rot[0];
        rot[1] = spell->rot[1];
        size.vec[1] = 4.0f;
        rot[2] = 0.0f;
        effect_particle_extra.unk_04 = 0.0f;
        effect_particle_extra.unk_08 = 0.0f;
        effect_particle_extra.unk_0C = 0.0f;
        effect_particle_extra.color[0] = effect_particle_extra.color[1] =
                effect_particle_extra.color[2] = 48.0f;
        size.vec[0] = 0.0f;
        Particle_Spawn(0x3B, 0x12, pos, rot, size.vec, color.vec);
    }
}
