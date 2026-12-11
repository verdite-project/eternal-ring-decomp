/*
 * func_00126CA0 (0x126CA0): near 5 of 104.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "include_asm.h"

INCLUDE_ASM(func_00126A78);

void Stage_SpinProps(void) {
    ModelInstance *prop;
    s32 i;

    for (i = 0; i < 16; i++) {
        prop = &stage_prop_model_slots[i + 0x35];
        prop->rot[1] += 0.005f;
        if (PI < prop->rot[1]) {
            prop->rot[1] -= TWO_PI;
        }

        if (prop->rot[1] < -PI) {
            prop->rot[1] += TWO_PI;
        }
    }
}

void func_00126CA0(void) {
    ModelInstance *model;
    Vec4 color;
    s32 phase;
    s32 frame;

    model = &stage_model_slots[0x182];
    func_001152D8(model, model->omd_packet_end, 0x100, 0.03f);
    func_00115408(model, model->omd_packet_end, 0x80, 0.1f);
    model = &stage_model_slots[0x184];
    func_001152D8(model, model->omd_packet_end, 0x100, 0.03f);
    func_00115408(model, model->omd_packet_end, 0x80, 0.1f);
    phase = game_frame_counter & 0x7F;
    model = stage_prop_model_slots;
    color.vec[3] = 180.0f;
    if (phase > 0x40) {
        phase = 0x80 - phase;
    }

    if (phase > 0x40) {
        phase = 0x40;
    }

    phase += 0x20;
    phase *= 2;
    color.vec[1] = phase;
    color.vec[0] = phase;
    phase = phase * 3 / 2;
    if (phase > 0xFF) {
        phase = 0xFF;
    }

    color.vec[2] = phase;
    ModelPacket_SetMeshColor(model, model->omd_packet_end, 1, &color);
    ModelPacket_SetMeshColor(model, model->omd_packet_end, 2, &color);
    if (D_001FFAA9[0] == 0) {
        frame = game_frame_counter & 0xF;
        D_01ADE260[0] = frame;
        func_00115CE8(0x2A40, 1, 0x13, frame << 6, 0, 0x40, 0x40, 0x2A40, 1, 0x13, 0, 0);
    }
}
