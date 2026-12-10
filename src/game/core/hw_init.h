/* Top-level hardware and disc archive startup sequence for Eternal Ring. */
#ifndef CORE_HW_INIT_H
#define CORE_HW_INIT_H

#include "common.h"

#define GS_MODE_INTERLACE_ON 1
#define GS_MODE_NTSC 2
#define GS_MODE_FRAME 1

extern u32 cd_archive_state[];
extern u8 cd_archive_entries[];

extern s32 save_card_b_cd_search_file(const char *archive_path);
extern void save_card_b_cd_read_header(u32 start_sector, void *header_buf);
#endif
