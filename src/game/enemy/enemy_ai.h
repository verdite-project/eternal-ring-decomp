/* Enemy debug menu handlers, shockwave push fields, and particle effects. */
#ifndef ER_ENEMY_ENEMY_AI_H
#define ER_ENEMY_ENEMY_AI_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "enemy/enemy_ops.h"
#include "entity/entity_ops.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/debug.h"

typedef struct {
    u8 pad00[0x190]; /* 0x000 */
    s16 flags[8]; /* 0x190 */
} EnemyDebugFlags;

typedef struct {
    s16 values_a[8]; /* 0x00 */
    struct {
        s16 low;
        s16 high;
    } pairs[8]; /* 0x10 */
} EnemyDebugParamGroup; /* 0x30 */

typedef struct {
    u8 pad00[0x10]; /* 0x00 */
    EnemyDebugParamGroup groups[8]; /* 0x10 */
} EnemyDebugParamTable;

typedef struct {
    u8 pad00[0x0C]; /* 0x00 */
    f32 tune_scale; /* 0x0C */
} EnemyDebugTuneData;

void enemy_debug_menu_edit_flags(EnemyDebugMenu *panel, ActorCtrl *ctrl, EnemyDebugFlags *flags);
void enemy_debug_menu_edit_params(
        EnemyDebugMenu *panel, ActorCtrl *ctrl, EnemyDebugParamTable *params);
void enemy_debug_menu_edit_scale(
        EnemyDebugMenu *panel, ActorCtrl *ctrl, EnemyDebugTuneData *tune_data);
void enemy_debug_menu_edit_transform(EnemyDebugMenu *panel, ActorCtrl *ctrl);
void enemy_debug_menu_edit_hit_state(EnemyDebugMenu *panel, ActorCtrl *ctrl);
void enemy_debug_menu_reset_pose(EnemyDebugMenu *panel, ActorCtrl *ctrl);
void shockwave_init_expand_3d(ShockwaveEffect *wave);
void shockwave_init_ring_rise(ShockwaveEffect *wave);
void shockwave_init_ring_fade(ShockwaveEffect *wave);
void shockwave_update_push_3d(ShockwaveEffect *wave);
void shockwave_update_expand_3d(ShockwaveEffect *wave);
void shockwave_update_ring_rise(ShockwaveEffect *wave);
void shockwave_update_ring_fade(ShockwaveEffect *wave);

extern DebugTuneS16 D_00330458[];
extern DebugTuneS16 D_003304C8[];
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern DebugTuneF32 D_00330638[];
extern DebugTuneF32 D_00330660[];
extern ActorTargetRange enemy_debug_transform;
extern ShockwaveCallback D_003306E8[];
extern f32 sin_cos_table[];
#endif
