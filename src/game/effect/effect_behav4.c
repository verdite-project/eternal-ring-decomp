/* Effect-driven creature flap wave and orb entry helpers (part 4: 0x001528E0 - 0x00152980). */
#include "common.h"
#include "effect/effect_behav.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/enemy.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

f32 effect_behav_calc_flap_wave(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;
    Bone *model = actor->bones;
    u8 anim_phase = model[40].anim_id;
    u16 state_id = model[40].frame_timer;
    s32 period = entity_act_c_get_anim_duration(actor, anim_phase);

    if ((s32)state_id > period / 2) {
        return 0.0f;
    }

    return sinf((((f32)state_id * -3.1415927f) / (f32)period) * 0.5f);
}

void effect_orb_enter(ActorCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, Orb_Init);
}
