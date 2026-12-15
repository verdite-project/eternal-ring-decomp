#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "include_asm.h"

void func_00126520(void) {
    ModelInstance *actor;
    s32 i;

    if (active_actor_slots[0].motion.fields.flags & 0x80) {
        stage_world_flags[0x43] = 1;
    }

    for (i = 0; i < 22; i++) {
        stage_model_slots[i].flags |= 3;
    }

    stage_model_slots[0x1A].flags |= 3;
    switch (stage_world_flags[0x45]) {
    case 1:
        for (i = 8; i < 14; i++) {
            stage_model_slots[i].flags &= ~3;
        }

        break;
    case 2:
        stage_model_slots[0].flags &= ~3;
        for (i = 3; i < 8; i++) {
            stage_model_slots[i].flags &= ~3;
        }

        for (i = 14; i < 22; i++) {
            stage_model_slots[i].flags &= ~3;
        }

        break;
    case 3:
        stage_model_slots[2].flags &= ~3;
        break;
    case 4:
        stage_model_slots[0x1A].flags &= ~3;
        stage_model_slots[1].flags &= ~3;
        break;
    }

    GsVram_ShiftDown(0x3240, 0x80, 0x80, 0x13, 1);
    actor = &stage_actor_model_slots[3];
    for (i = 0; i < actor->part_count; i++) {
        actor->bones[i].environment_mapped = 1;
    }

    GsVram_ShiftDown(0x2040, 0x40, 0x40, 0, 1);
    for (i = 0; i < 4; i++) {
        stage_model_slots[0x16 + i].flags |= 1;
        stage_model_slots[0x16 + i].flags2 |= 4;
    }
}

void Stage_BobFloatingModels(void) {
    ModelInstance *slot;
    f32 bob;
    s32 i;

    slot = &stage_model_slots[0x236];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    func_00115408(slot, slot->omd_packet_end, 0.8f, 0x50);
    bob = sin_cos_table[(u8)game_frame_counter << 4] * 0.02f;
    for (i = 0; i < 61; i++) {
        slot->pos[1] += bob;
        slot++;
    }

    slot = &stage_model_slots[0x2C9];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    func_00115408(slot, slot->omd_packet_end, 0.8f, 0x50);
    if (stage_world_flags[0xAE] == 1) {
        GsVram_ShiftDown(0x3240, 0x80, 0x80, 0x13, 1);
    }
}

void Stage_CenterModelsOnCamera(void) {
    stage_model_slots[1].pos[0] = game_camera.pos[0] + 1.0f;
    stage_model_slots[1].pos[2] = game_camera.pos[2];
    stage_model_slots[1].rot[1] += 0.001f;
    stage_model_slots[0].pos[0] = game_camera.pos[0] + 1.0f;
    stage_model_slots[0].pos[2] = game_camera.pos[2];
    GsVram_ShiftDown(0x3240, 0x80, 0x80, 0x13, 1);
    if (game_camera.pos[2] < 8800.0f) {
        stage_model_slots[0].flags &= ~3;
        stage_model_slots[1].flags &= ~3;
    } else {
        stage_model_slots[0].flags |= 3;
        stage_model_slots[1].flags |= 3;
    }
}
