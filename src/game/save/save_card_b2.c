/* Scripted bone/trig opcodes and CD archive initialization/read helpers. */
#include "common.h"
#include "game/core.h"
#include "save/save_card_b.h"
#include "game/save.h"
#include "game/script.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"

void save_card_b_get_entity_bone_pos(ScriptCmd *cmd) {
    f32 pos[4];
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);

    if (entity != NULL) {
        func_00113ED8((s32)entity, cmd->args[2].value.as_s32, pos, cmd->args[3].value.as_s32);
        /* retail called this without a prototype: the float goes over as a double */
        CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
                &cmd->args[4], pos[0]);
        CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
                &cmd->args[5], pos[1]);
        CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
                &cmd->args[6], pos[2]);
    }

    cmd->opcode = 0;
}

void save_card_b_eval_sin(ScriptCmd *cmd) {
    s32 idx = ((s32)((cmd->args[0].value.as_f32 * 4096.0f) / TWO_PI) + 0x1000) % 0x1000;

    /* retail called this without a prototype: the float goes over as a double */
    CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
            &cmd->args[1], sin_cos_table[idx]);
    cmd->opcode = 0;
}

void save_card_b_eval_cos(ScriptCmd *cmd) {
    s32 idx = ((s32)((cmd->args[0].value.as_f32 * 4096.0f) / TWO_PI) + 0x1000) % 0x1000;

    /* retail called this without a prototype: the float goes over as a double */
    CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
            &cmd->args[1], sin_cos_table[idx + 0x400]);
    cmd->opcode = 0;
}

void save_card_b_cd_init(void) {
    ((s32 (*)(s32))sceCdInit)(0);
}

s32 save_card_b_cd_search_file(const s8 *archive_path) {
    while (sceCdSearchFile((struct sceCdlFILE *)&cd_archive_state, (const char *)archive_path) ==
            0) {
    }

    FlushCache(0);

    return 1;
}

void save_card_b_cd_seek_entry(s32 entry_index) {
    ((s32 (*)(s32))sceCdSeek)(
            cd_archive_state.base_lsn + cd_archive_entries[entry_index].offset + 0x10);
}

void save_card_b_cd_seek_last(void) {
    ((s32 (*)(void))sceCdSeek)();
}

s32 save_card_b_cd_read_header(s32 start_sector, void *header_buf) {
    cd_archive_state.read_mode.spindlctrl = 1;
    cd_archive_state.read_mode.trycount = 0;
    cd_archive_state.read_mode.datapattern = 0;
    cd_archive_state.read_mode.pad = 0;
    FlushCache(0);
    while (sceCdRead(start_sector, 0x10, header_buf, D_001F6BB0) == 0) {
    }

    sceCdSync(0);
    FlushCache(0);

    return 0;
}
