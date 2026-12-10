/* Reads one entry of the CD archive into memory. */
#include "common.h"
#include "game/core.h"
#include "sdk/eekernel.h"
#include "sdk/libcdvd.h"

s32 CdArchive_ReadEntry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait) {
    s32 result = 1;

    if (cd_archive_state.sector_count == 0) {
        cd_archive_state.sector_count = sector_count;
        cd_archive_state.active_entry = entry_index + 1;
        cd_archive_state.read_mode.trycount = 0;
        cd_archive_state.read_mode.spindlctrl = 0;
        cd_archive_state.read_mode.datapattern = 0;
        cd_archive_state.read_mode.pad = 0;
        cd_archive_state.last_completed = 0;
        cd_archive_state.read_buf = dst_buf;
        FlushCache(0);
        while (sceCdRead(cd_archive_state.base_lsn + cd_archive_entries[entry_index].offset + 0x10,
                       cd_archive_entries[entry_index].sectors, dst_buf,
                       &cd_archive_state.read_mode) == 0) {
        }

        if (sync_wait) {
            sceCdSync(0);
            FlushCache(0);
            cd_archive_state.sector_count = 0;
            cd_archive_state.active_entry = 0;
        }

        result = 0;
    }

    return result;
}
