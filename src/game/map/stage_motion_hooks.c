#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/math.h"

void Stage_SlideAndWrapModels(void) {
    ModelInstance *slot;
    s32 i;
    s32 j;

    slot = &stage_model_slots[0x145];
    if (D_0020006B[0] == 0) {
        gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 9);
        for (i = 0; i < 16; i++) {
            slot->flags |= 1;
            if (slot->pos[2] < -1400.0f) {
                slot->rot[0] += 0.02617994f;
            } else {
                slot->rot[0] = 0.0f;
            }

            slot->pos[2] -= 8.0f;
            if (slot->pos[2] < -1700.0f) {
                slot->pos[2] = 3000.0f;
            }

            /* retail calls it with no prototype in scope (implicit int) */
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    slot, slot->pos, slot->rot, slot->scale);
            for (j = 0; j < slot->part_count; j++) {
                ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
                Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
            }

            slot++;
        }
    } else {
        for (i = 0; i < 16; i++) {
            slot->rot[0] = 0.0f;
            slot->flags |= 1;
            slot->pos[2] = slot->info->pos[2];
            /* retail calls it with no prototype in scope (implicit int) */
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    slot, slot->pos, slot->rot, slot->scale);
            for (j = 0; j < slot->part_count; j++) {
                ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
                Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
            }

            slot++;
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
    func_00115408(model, model->omd_packet_end, 0.1f, 0x80);
    model = &stage_model_slots[0x184];
    func_001152D8(model, model->omd_packet_end, 0x100, 0.03f);
    func_00115408(model, model->omd_packet_end, 0.1f, 0x80);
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
    /* retail calls it with no prototype in scope (implicit int) */
    CALL_UNPROTOTYPED(s32, ModelPacket_SetMeshColor, (ModelInstance *, u8 *, s32, Vec4 *))(
            model, model->omd_packet_end, 1, &color);
    /* retail calls it with no prototype in scope (implicit int) */
    CALL_UNPROTOTYPED(s32, ModelPacket_SetMeshColor, (ModelInstance *, u8 *, s32, Vec4 *))(
            model, model->omd_packet_end, 2, &color);
    if (D_001FFAA9[0] == 0) {
        frame = game_frame_counter & 0xF;
        stage_hook_vars[0] = frame;
        GsVram_CopyRectReverse(0x2A40, 1, 0x13, frame << 6, 0, 0x40, 0x40, 0x2A40, 1, 0x13, 0, 0);
    }
}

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
