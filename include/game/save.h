#ifndef ER_GAME_SAVE_H
#define ER_GAME_SAVE_H

#include "common.h"
#include "sdk/libmc.h"

#define MC_SAVE_SLOT_KB 100
#define MC_CARD_TYPE_PS2 2
#define MC_HAS_PS2_CARD \
    (mc_save_work.ps2_card_present[0] != 0 || mc_save_work.ps2_card_present[1] != 0)
#define MC_HAS_SAVE_SPACE                                \
    (mc_save_work.save_space_kb[0] >= MC_SAVE_SLOT_KB || \
            mc_save_work.save_space_kb[1] >= MC_SAVE_SLOT_KB)

/* The memory card session: the frame count, the pending libmc request and its result, the
   current state, the card type and free space, the port, the directory listing and the save
   slot table, and per port the PS2 card and space checks used on the title screen. */
typedef struct {
    s32 frame_counter;
    s32 mc_state;
    s32 sync_result;
    s32 pad_0C;
    s32 current_op;
    s32 card_type;
    s32 free_blocks;
    s32 port;
    s32 slot;
    s32 sync_cmd;
    s32 sync_done;
    s32 choice;
    s32 file_count;
    s32 info_checked;
    s32 active_slot;
    s32 sub_step;
    sceMcTblGetDir dir[8];
    char slot_titles[8][68];
    s32 slot_to_dir[8];
    s32 dir_to_slot[8];
    s32 mc_fd;
    s32 pending_op;
    s32 mode;
    s32 loaded_count;
    s32 total_to_load;
    s8 ps2_card_present[2];
    u16 op_seq;
    s32 save_space_kb[2]; /* includes 100 KB for each directory returned by the scan */
    s32 card_format;
    u8 pad_4C4[0x3C];
    /* 8-aligned in retail: tests of both ps2_card_present bytes load them as one doubleword */
} __attribute__((aligned(8))) McSaveWork;

/* The directory lookup also returns its intermediate address when a save exists. */
typedef union {
    uptr addr;
    s32 *entry;
} McSlotDirectoryAddress;

/* The save data image in stage_asset_buf_a: copies of the game state arrays, written to and
   read from the memory card file, and a flag set once it was filled. */
typedef struct {
    u32 clock_state[6];
    u8 pad_0018[0x08];
    u32 render_work[0x80];
    u32 game_work[0x140];
    u32 field_state_a[0x640];
    u32 field_state_b[0x190];
    StageEntitySpawnFlags entity_spawn_flags;
    u32 camera_anchor[0x10];
    u32 map_state_a[0x1400];
    u32 map_state_b[0x1400];
    u32 item_flags_a[4];
    u32 item_flags_b[0x20];
    u32 ring_counts[0x20];
    u32 magic_levels[0x10];
    u8 pad_D470[0x138F];
    s8 valid;
} SavePackBuffer;

extern McSaveWork mc_save_work;
extern char mc_icon_title[68];
/* the area names shown in the save slot list, indexed by the area number of a save's title */
extern char area_names[][32];

void save_card_b_cd_init(void);
void CdArchive_SeekEntry(s32 entry_index);
void CdArchive_SeekSector(s32 sector);
s32 McSave_ShowFormatFailed(void);
s32 McSave_ShowLoadFailed(void);
s32 McSave_ShowNoSavedData(void);
s32 McSave_ShowInsertCard(void);
s32 McSave_ShowNoCard(void);
void McSave_DrawPromptBox(const char *text, s32 text_y, s32 char_count);
void McSave_DrawColoredPromptBox(const char *text, s32 text_y, s32 char_count);
void SaveData_PackBuffer(void);
s32 SaveData_UnpackBuffer(void);
void McSave_CallbackStubA(void);
void McSave_CallbackStubB(void);
s32 McSave_UnformatCard(void);
void MovieAlloc_Init(u32 base, u32 size);
u32 MovieAlloc_Alloc(s32 size, u32 align);
s32 Movie_PlayFile(const s8 *name, u32 buffer, u32 size, s32 allow_skip);
s32 Movie_RunStream(const s8 *name, s32 allow_skip);
void Movie_Yield(void);
void Movie_StopPlayback(void);
void Movie_IdleThread(void *argument);
void Movie_DebugPrint(char *message);
s32 save_ui_a_calc_accel_frames(f32 step, f32 target_dist);
s32 save_ui_a_signf(f32 value);
f32 save_ui_a_deg_to_rad(f32 deg);
void Movie_InitPlayback(char *file_path);
s32 save_card_b_cd_search_file(const char *archive_path);
s32 save_card_b_cd_read_header(s32 start_sector, void *header_buf);
s32 McSave_UpdateScreen(void);
s32 McSave_CheckDirectory(void);
s32 McSave_WatchPorts(void);
s32 McSave_RequestCardInfo(void);
s32 McSave_CheckCard(void);
s32 McSave_PollCardInfo(void);
s32 McSave_RequestDir(void);
void McSave_Noop(void);
s32 func_001C2448(void);
s32 McSave_PickSlot(void);
s32 McSave_ConfirmSlot(void);
s32 McSave_OpenWriteFile(char *path);
s32 McSave_OpenReadFile(char *path);
s32 McSave_WriteFile(void *buf, s32 size);
s32 McSave_ReadFile(void *buf, s32 size);
s32 McSave_CloseFile(void);
s32 McSave_CreateSlotDirectory(void);
s32 func_001C3118(void);
s32 func_001C3980(void);
s32 McSave_AskFormat(void);
s32 McSave_AskCheckAgain(void);
s32 McSave_FormatCard(void);
s32 func_001C4118(void);
s32 McSave_ShowCardSwitched(void);
s32 McSave_ShowCardRemoved(void);
s32 McSave_ShowNoSpace(void);
s32 McSave_UpdateUnformat(void);
s32 McSave_RunUnformat(void);
void McSave_BuildIconSys(void);
#endif
