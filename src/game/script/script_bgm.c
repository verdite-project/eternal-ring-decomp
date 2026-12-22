#include "common.h"
#include "game/core.h"
#include "game/item.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/ui.h"

/* Script commands that load the stage BGM and start a streamed track. Retail called the sound
 * functions without prototypes (int return, which decides the registers): CALL_UNPROTOTYPED. */

void Script_LoadBgmPack(ScriptCmd *cmd) {
    u8 reserved[0x80]; /* unused: retail reserves the stack space */
    u8 *buf = memory_arena->primary_base;

    (void)reserved;
    switch (cmd->state) {
    case 0:
        CALL_UNPROTOTYPED(s32, Sound_FreeStageBgm, (void))();
        cmd->state++;
        break;
    case 1:
        CdArchive_ReadEntry(cmd->args[0].value.as_s32 + 0x708, buf, 1, 0);
        cmd->state++;
        break;
    case 2:
        if (cd_archive_state.last_completed != 0) {
            cmd->state++;
        }

        break;
    case 3:
        CALL_UNPROTOTYPED(s32, Sound_QueueBgmPack, (s32, void *))(cmd->args[0].value.as_s32, buf);
        cmd->state++;
        break;
    case 4:
        if (sound_w41_i_step_load_bgm_pack() != 0) {
            cmd->opcode = 0;
        }

        break;
    }
}

void Script_LoadStageBgmPack(ScriptCmd *cmd) {
    u8 reserved[0x80]; /* unused: retail reserves the stack space */
    u8 *buf = memory_arena->primary_base;
    u8 kind = memory_arena->stage_header->settings.bgm_kind;

    (void)reserved;
    switch (cmd->state) {
    case 0:
        if (cd_archive_state.active_entry == 0) {
            CALL_UNPROTOTYPED(s32, Sound_FreeStageBgm, (void))();
            cmd->state++;
        }

        break;
    case 1:
        CdArchive_ReadEntry(kind + 0x708, buf, 1, 0);
        cmd->state++;
        break;
    case 2:
        if (cd_archive_state.last_completed != 0) {
            cmd->state++;
        }

        break;
    case 3:
        CALL_UNPROTOTYPED(s32, Sound_QueueBgmPack, (s32, void *))(kind, buf);
        cmd->state++;
        break;
    case 4:
        if (sound_w41_i_step_load_bgm_pack() != 0) {
            cmd->opcode = 0;
        }

        break;
    }
}

void Script_PlayStream(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        /* a third argument the function does not take */
        CALL_UNPROTOTYPED(s32, Sound_StartStreamSlot, (s32, s32, s32))(
                cmd->args[0].value.as_s32, cmd->args[1].value.as_s32, cmd->args[2].value.as_s32);
        cmd->step = 1;
    }

    if (sound_ops_a_remote_stream_cmd() != 0) {
        Sound_ResumeStream();
        cmd->opcode = 0;
    }
}
