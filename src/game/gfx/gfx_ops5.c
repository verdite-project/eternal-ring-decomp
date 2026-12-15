/* Stage ambient lightning, gear rotation, and pendulum oscillation updates. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include "core/game.h"
#include "sdk/stdlib.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/player.h"

void gfx_update_ambient_lightning(void) {
    ModelInstance *slot;
    s32 roll;

    slot = &stage_model_slots[0xC];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    if (player_render_work.aura_timers[AURA_PROTECT] == 0) {
        roll = rand();
        if (roll == (roll / 0x800) * 0x800) {
            Stage_PushOverlayQueue(0);
            D_001FFB02[0] = 0xE10;
        }
    }
}

void gfx_rotate_stage_gears(void) {
    ModelInstance *slots;
    f32 rot_2;

    slots = stage_model_slots;
    rot_2 = slots[2].rot[1];
    slots[3].rot[1] += 0.0012f;
    slots[4].rot[1] -= 0.0012f;
    slots[2].rot[1] = rot_2 + 0.001f;
}

void gfx_stage_nop_c(void) {}

void gfx_update_pendulum_stage(void) {
    ModelInstance *slot;
    f32 angle;

    slot = &stage_model_slots[1];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    func_00115408(slot, slot->omd_packet_end, 0.3f, 0x50);
    if ((game_frame_counter & 0xFFF) < 0x801U) {
        slot = &stage_prop_model_slots[5];
        angle = slot->rot[2] + sin_cos_table[game_frame_counter & 0x7FF] * 0.02f;
        slot->rot[2] = angle;
        if (angle > PI) {
            slot->rot[2] = angle - TWO_PI;
        }

        if (slot->rot[2] < -PI) {
            slot->rot[2] += TWO_PI;
        }
    }
}
