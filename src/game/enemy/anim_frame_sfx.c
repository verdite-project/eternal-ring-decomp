#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/sound.h"

void func_001527B0(ActorCtrl *ctrl, ModelInstance *actor) {
    u32 i;
    u16 frame;

    if (!(actor->anim_flags & 2)) {
        return;
    }

    frame = actor->bones[40].frame_timer;
    switch (actor->bones[40].anim_id) {
    case 11:
        for (i = 0; i < 4; i++) {
            if (frame == (s32)D_003302A0[i]) {
                sound_ops_a_play_se_3d(ctrl->actor->data->sfx_ids[18], 0x7F,
                        ctrl->actor->bones[20].mat[3], D_0035BF88);
                break;
            }
        }

        break;
    case 0:
        if (frame == (s32)D_0035BF8C) {
            sound_ops_a_play_se_3d(ctrl->actor->data->sfx_ids[18], 0x7F,
                    ctrl->actor->bones[20].mat[3], D_0035BF88);
        }

        break;
    case 9:
        if (frame == (s32)D_0035BF90) {
            sound_ops_a_play_se_3d(ctrl->actor->data->sfx_ids[20], 0x7F,
                    ctrl->actor->bones[20].mat[3], D_0035BF88);
        }

        break;
    }
}
