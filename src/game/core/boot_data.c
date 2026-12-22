/* Boot-time subsystem initialization and common archive table binding. */
#include "common.h"
#include "game/core.h"
#include "game/item.h"
#include "game/enemy.h"
#include "game/ring.h"
#include "game/ui.h"

void Boot_InitSubsystems(void) {
    Memory_InitArenas();
    item_act_h_reset_font_state();
    memory_sub_cursor = func_001589C0(memory_sub_cursor);
    Sound_InitAudioSystem();
    /* Retail assumes an integer result before loading the archive base. */
    CALL_UNPROTOTYPED(s32, Sound_LoadEffectVoiceBank, (void))();
    common_archive_ptr = common_archive_buf;
    Boot_LoadCommonArchive(common_archive_ptr);
    game_work_state.boot_flags[0] = 0;
    game_work_state.boot_flags[1] = 0;
    game_work_state.boot_flags[2] = 0;
    game_work_state.boot_flags[3] = 2;
}

static inline void *CommonArchive_GetDataInline(u8 *base, const CommonArchiveEntry *entry) {
    return base + entry->offset;
}

void Boot_LoadCommonArchive(u8 *archive_buf) {
    CommonArchiveEntry *entries[32];
    CommonArchiveHeader *header;
    CommonArchiveEntry *entry_cursor;
    s32 entry_index;

    CdArchive_ReadEntry(4, archive_buf, 0, 1);
    header = (CommonArchiveHeader *)archive_buf;
    entry_cursor = header->entries;
    for (entry_index = 0; entry_index < header->entry_count; entry_index++) {
        entries[entry_index] = entry_cursor;
        entry_cursor++;
    }

    /* Retail calls the font and UI loaders without their void prototypes. */
    CALL_UNPROTOTYPED(s32, item_act_h_init_font_data, (u8 *))(
            CommonArchive_GetDataInline(archive_buf, entries[0]));
    CALL_UNPROTOTYPED(s32, Ui_InitImageTable, (u8 *))(
            CommonArchive_GetDataInline(archive_buf, entries[1]));
    actor_data_table = CommonArchive_GetDataInline(archive_buf, entries[2]);
    spell_def_table = CommonArchive_GetDataInline(archive_buf, entries[3]);
    spell_entry_table = CommonArchive_GetDataInline(archive_buf, entries[4]);
    ring_info_table = CommonArchive_GetDataInline(archive_buf, entries[5]);
    item_info_table = CommonArchive_GetDataInline(archive_buf, entries[6]);
    magic_info_table = CommonArchive_GetDataInline(archive_buf, entries[7]);
}
