/* Entity sentinel, caster, and patrol AI state machines and helpers. */
#ifndef ER_ENTITY_ENTITY_AI_H
#define ER_ENTITY_ENTITY_AI_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 x;
    f32 y;
} EntityOffsetPair;

typedef struct {
    u16 active; /* 0x00 */
    u8 pad_02[6]; /* 0x02 */
    ActorCtrl *owner; /* 0x08 */
    u8 pad_0C[0x68]; /* 0x0C */
    u8 *data_ptr; /* 0x74 */
} EntityAiSummon;

typedef struct {
    u8 pad_00[8]; /* 0x00 */
    ActorCtrl *owner; /* 0x08 */
} EntityAiHitInfo;

typedef void (*EntityAiSubActionFn)(ActorCtrl *ctrl, ModelInstance *target);
typedef void (*EntityAiUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*EntityAiHitFn)(ActorCtrl *ctrl);
typedef void (*EntityAiDamageFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef s32 (*EntityAiHitCheckFn)(ActorCtrl *ctrl, EntityAiHitInfo *hit);

void entity_sentinel_spawn_wait(ActorCtrl *ctrl, ModelInstance *target);
void entity_sentinel_idle_or_attack(ActorCtrl *ctrl, ModelInstance *target);
void entity_sentinel_pursue_action(ActorCtrl *ctrl, ModelInstance *target);
void entity_sentinel_stop_move(ActorCtrl *ctrl);
void entity_sentinel_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_sentinel_check_owner_hit(ActorCtrl *ctrl, EntityAiHitInfo *hit);
void entity_sentinel_on_hit(ActorCtrl *ctrl);
void entity_sentinel_on_die(ActorCtrl *ctrl, ModelInstance *actor);
void entity_ai_set_sub_action(ActorCtrl *ctrl, EntityAiSubActionFn action_fn);
void entity_sentinel_advance_offset(ActorCtrl *ctrl);
void entity_ai_aim_at_target(ActorCtrl *ctrl, ModelInstance *actor, f32 turn_rate);
void entity_caster_init(ActorCtrl *ctrl);
void entity_caster_idle(ActorCtrl *ctrl);
void entity_caster_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
void entity_caster_on_hit(ActorCtrl *ctrl);
void entity_caster_on_die(ActorCtrl *ctrl, void *target);
void entity_caster_update(ActorCtrl *ctrl, ModelInstance *actor);
void entity_caster_aim_bones(ActorCtrl *ctrl, ModelInstance *actor);
void entity_caster_ensure_summon(ActorCtrl *ctrl);
void entity_ai_reset_sub_timers(ActorCtrl *ctrl);
void entity_patrol_init(ActorCtrl *ctrl);

extern s32 current_stage_id;
extern f32 D_003302E0[];
extern f32 D_0035C03C;
extern f32 D_0035C040;
extern f32 D_0035C044;
extern f32 D_0035C048;
extern f32 D_0035C04C;
extern f32 D_0035C050;
extern f32 D_0035C054;
extern f32 D_0035C058;
extern f32 D_0035C05C;
extern f32 D_0035C060;
extern f32 D_0035C064;
extern f32 D_0035C068;
extern EntityOffsetPair D_003302F0[];
extern f32 D_0035C0A8;
extern f32 D_0035C0AC;
extern f32 D_0035C0C0;
extern u8 D_00330310[];
extern u8 D_00330320[];
extern f32 D_0035C070;
extern f32 D_0035C074;

s32 func_00154800(ActorCtrl *ctrl, EntityAiSummon *summon);
#endif
