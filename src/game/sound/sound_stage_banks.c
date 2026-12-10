#include "common.h"
#include "include_asm.h"
#include "core/game.h"
#include "core/memory.h"
#include "game/item.h"
#include "game/sound.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"

void Sound_LoadStageSeVoice(void) {
    StageHeader *header = memory_arena->stage_header;

    bgm_driver_state->stage_se_voice = SoundDriver_LoadVoice(5, header->sound_data[0],
            header->sound_sizes[0], header->sound_data[1], header->sound_sizes[1], 0);
    while (SoundDriver_StepUpload() == 0) {
    }

    if (bgm_driver_state->stage_se_voice < 0) {
        game_work_state.se_voice_load_failed = 1;
    }

    SoundDriver_ResendVoiceSamples(bgm_driver_state->stage_se_voice, 0);
    while (SoundDriver_StepUpload() == 0) {
    }

    while (SoundDriver_IsTransferDone(0) == 0) {
    }

    SoundDriver_FreeSampleBuffer(bgm_driver_state->stage_se_voice);
    FlushCache(0);
    sceGsSyncV(0);
}

void Sound_LoadStageBgm(void) {
    BgmTag unused_tag = D_0035C1C0[0];
    StageHeader *header = memory_arena->stage_header;
    u8 kind = header->bgm_kind;
    s32 i;

    (void)unused_tag;
    bgm_driver_state->voice_ids[0] = SoundDriver_LoadVoice(0, header->sound_data[2],
            header->sound_sizes[2], header->sound_data[3], header->sound_sizes[3], 0);
    if (bgm_driver_state->voice_ids[0] < 0) {
        game_work_state.bgm_voice_load_failed = 1;
    }

    SoundDriver_ResendVoiceSamples(bgm_driver_state->voice_ids[0], 0);
    while (SoundDriver_StepUpload() == 0) {
    }

    while (SoundDriver_IsTransferDone(0) == 0) {
    }

    SoundDriver_FreeSampleBuffer(bgm_driver_state->voice_ids[0]);
    bgm_driver_state->mode = memory_arena->stage_header->bgm_mode;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->seq_ids[i] = -1;
    }

    if (bgm_driver_state->mode == 1) {
        for (i = 0; i < 4; i++) {
            bgm_driver_state->seq_ids[i] = SoundDriver_LoadSequence(i,
                    bgm_driver_state->voice_ids[0], memory_arena->stage_header->sound_data[i + 4],
                    memory_arena->stage_header->sound_sizes[i + 4]);
            while (SoundDriver_StepUpload() == 0) {
            }
        }
    } else {
        bgm_driver_state->seq_ids[0] = SoundDriver_LoadSequence(0, bgm_driver_state->voice_ids[0],
                memory_arena->stage_header->sound_data[4],
                memory_arena->stage_header->sound_sizes[4]);
        while (SoundDriver_StepUpload() == 0) {
        }
    }

    if (kind == 0xD) {
        bgm_driver_state->mode = 2;
    }

    if (kind == 0x11) {
        bgm_driver_state->mode = 2;
    }

    if (kind == 0x18) {
        bgm_driver_state->mode = 2;
    }

    if (kind == 0x1A) {
        bgm_driver_state->mode = 2;
    }

    bgm_driver_state->current_slot = -1;
    FlushCache(0);
    sceGsSyncV(0);
}

INCLUDE_ASM(func_00163A58);
