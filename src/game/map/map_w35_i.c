/* Map zone C guardian death handler and animation mode helpers (0x00151200 - 0x0015132C). */
#include "common.h"
#include "map/map_w35_i.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"
#include "game/map.h"

void map_w35_i_guardian_die(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        ctrl->velocity[1] = 0.0f;
        ctrl->gravity = 0.2f;
        entity_play_sfx_1c6(ctrl);
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
        ctrl->step_state += 1;
    }

    effect_burst_run(ctrl, actor);
    ctrl->velocity[1] += ctrl->gravity;
    ctrl->motion.fields.flags |= 8;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}

s32 map_w35_i_set_anim_mode(ActorCtrl *ctrl, s8 anim_mode, s32 blend, f32 blend_speed) {
    if (ACTOR_WORK(ctrl, ActorWorkAim)->phase != anim_mode) {
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = anim_mode;
        ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    }

    return entity_act_c_blend_or_play(ctrl, 2, (u8)anim_mode,
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer, (s16)blend, blend_speed, 1);
}

s32 map_w35_i_set_track_mode(ActorCtrl *ctrl, s8 track_mode) {
    if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != track_mode) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = track_mode;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    }

    return entity_act_c_blend_or_play(
            ctrl, 1, (u8)track_mode, ACTOR_WORK(ctrl, ActorWorkAim)->move_timer, 0x78, 0.06f, 1);
}
