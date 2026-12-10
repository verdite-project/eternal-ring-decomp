/* Actor model flag sync and actor range dispatch helpers. */
#ifndef ER_UI_UI_W29_G_H
#define ER_UI_UI_W29_G_H

#include "common.h"
#include "actor.h"

extern ModelInstance *stage_model_slots;

extern void entity_act_e_dispatch_actor_action(ActorCtrl *slot);
extern s32 actor_update_range_flag(ActorCtrl *slot);
s32 ui_w29_g_sync_actor_model_flag(ActorCtrl *slot);
void ui_w29_g_reset_actor_and_update_range(ActorCtrl *slot, ModelInstance *actor);
#endif
