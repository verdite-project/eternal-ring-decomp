/* Player spell floor snap, camera attenuation, and target aura helpers. */
#ifndef ER_PLAYER_PLAYER_W33_D_H
#define ER_PLAYER_PLAYER_W33_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x1A2]; /* 0x000 */
    s16 max_hp; /* 0x1A2 */
    u8 pad_1A4[0x5C]; /* 0x1A4 */
} PlayerW33DEnemyDef;

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern PlayerW33DEnemyDef *D_0035B8D4;

extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
s32 player_w33_d_snap_target_to_floor(Spell *spell);
f32 player_w33_d_calc_cam_dist_atten(Spell *spell, f32 max_dist);
f32 player_w33_d_get_target_hp_ratio(Spell *spell);
void player_w33_d_emit_target_aura(Spell *spell, f32 scale_factor);
f32 player_w33_d_get_target_scale(Spell *spell);
s32 player_w33_d_snap_to_target_center(Spell *spell);
#endif
