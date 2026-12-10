/* Entity texture scroll and VRAM shift helper (0x00127658 - 0x001276AC). */
#include "common.h"
#include "entity/entity_act_a.h"
#include "actor.h"
#include "game/core.h"
#include "game/entity.h"

void entity_act_a_scroll_tex_and_shift_vram(void) {
    ModelInstance *slots;
    f32 pos_y;

    slots = stage_model_slots;
    pos_y = ((EntityActATexScroll *)slots[1].info)->y +
            sin_cos_table[(u8)game_frame_counter << 4] * 6.0f;
    slots[1].pos[1] = pos_y;
    slots[2].pos[1] = pos_y;
    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
}
