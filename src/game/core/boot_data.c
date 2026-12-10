/* Boot-time subsystem initialization and common archive table binding. */
#include "core/boot_data.h"
#include "core/game.h"
#include "core/memory.h"
#include "game/core.h"
#include "game/item.h"
#include "game/enemy.h"
#include "game/ring.h"

/* retail calls it as returning int (no prototype in scope); it returns nothing */
extern s32 item_w29_c_load_se_voice_bank(void);
/* retail calls it as returning int (no prototype in scope); it returns nothing */
extern s32 item_act_h_init_font_data(u8 *data);
/* retail calls it as returning int (no prototype in scope); it returns nothing */
extern s32 Ui_InitImageTable(u8 *data);
extern s32 func_001C16C0(int guard_flag, char *base, int flags, int mode);

void Boot_InitSubsystems(void) {
    Memory_InitArenas();
    item_act_h_reset_font_state();
    D_0035B86C = func_001589C0(D_0035B86C);
    Sound_InitAudioSystem();
    item_w29_c_load_se_voice_bank();
    common_archive_ptr = common_archive_buf;
    Boot_LoadCommonArchive(common_archive_ptr);
    game_work_state.boot_flags[0] = 0;
    game_work_state.boot_flags[1] = 0;
    game_work_state.boot_flags[2] = 0;
    game_work_state.boot_flags[3] = 2;
}

void Boot_LoadCommonArchive(u8 *archive_buf) {
    CommonArchiveEntry *entries[32];
    CommonArchiveHeader *header;
    CommonArchiveEntry *entry_cursor;
    s32 entry_index;

    func_001C16C0(4, (char *)archive_buf, 0, 1);
    header = (CommonArchiveHeader *)archive_buf;
    entry_cursor = (CommonArchiveEntry *)(header + 1);
    for (entry_index = 0; entry_index < header->entry_count; entry_index++) {
        entries[entry_index] = entry_cursor;
        entry_cursor++;
    }

    item_act_h_init_font_data(archive_buf + entries[0]->offset);
    Ui_InitImageTable(archive_buf + entries[1]->offset);
    D_0035B8D4 = archive_buf + entries[2]->offset;
    spell_def_table = archive_buf + entries[3]->offset;
    spell_entry_table = (RingDef *)(archive_buf + entries[4]->offset);
    ring_info_table = (RingInfo *)(archive_buf + entries[5]->offset);
    item_info_table = archive_buf + entries[6]->offset;
    magic_info_table = archive_buf + entries[7]->offset;
}
