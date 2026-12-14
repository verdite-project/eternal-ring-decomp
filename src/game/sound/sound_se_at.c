#include "common.h"
#include "include_asm.h"
#include "game/sound.h"

s32 Sound_PlaySeAtPoint(
        s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range) {
    se_voice_scratch_ptr->state = 1;
    se_voice_scratch_ptr->sound_id = sound_id;
    se_voice_scratch_ptr->se_id = se_id;
    if (program != 0) {
        se_voice_scratch_ptr->program = program;
    } else {
        se_voice_scratch_ptr->program = 0x3C;
    }

    se_voice_scratch_ptr->flags = 0;
    se_voice_scratch_ptr->range = range;
    se_voice_scratch_ptr->local_pos[0] = pos_x;
    se_voice_scratch_ptr->local_pos[1] = pos_y;
    se_voice_scratch_ptr->local_pos[2] = pos_z;
    se_voice_scratch_ptr->pos = 0;

    return Sound_StartSeVoice();
}

s32 Sound_PlaySeLoopAtPoint(
        s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range) {
    se_voice_scratch_ptr->state = 2;
    se_voice_scratch_ptr->sound_id = sound_id;
    se_voice_scratch_ptr->se_id = se_id;
    if (program != 0) {
        se_voice_scratch_ptr->program = program;
    } else {
        se_voice_scratch_ptr->program = 0x3C;
    }

    se_voice_scratch_ptr->flags = 1;
    se_voice_scratch_ptr->range = range;
    se_voice_scratch_ptr->local_pos[0] = pos_x;
    se_voice_scratch_ptr->local_pos[1] = pos_y;
    se_voice_scratch_ptr->local_pos[2] = pos_z;
    se_voice_scratch_ptr->pos = 0;

    return Sound_StartSeVoice();
}
