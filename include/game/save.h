#ifndef ER_GAME_SAVE_H
#define ER_GAME_SAVE_H

#include "common.h"
#include "sdk/libmc.h"

/* The memory card session: the frame count, the pending libmc request and its result, the
   current state, the card type and free space, the port, the directory listing and the save
   slot table, and per port whether a game save is present and its free space. */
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
    s32 format_status;
    s32 file_count;
    s32 info_checked;
    s32 active_slot;
    s32 sub_step;
    sceMcTblGetDir dir[8];
    u8 slot_headers[8][0x44];
    s32 slot_to_dir[8];
    s32 dir_to_slot[8];
    s32 mc_fd;
    s32 pending_op;
    s32 mode;
    s32 loaded_count;
    s32 total_to_load;
    s8 slot_has_data[2];
    u16 op_seq;
    s32 card_free_kb[2];
    s32 card_format;
    u8 pad_4C4[0x3C];
} McSaveWork;

extern McSaveWork mc_save_work;

void save_card_b_cd_init(void);
void save_card_b_cd_seek_entry(s32 entry_index);
s32 McSave_ShowFormatFailed(void);
s32 McSave_ShowLoadFailed(void);
s32 McSave_ShowNoSavedData(void);
s32 McSave_ShowInsertCard(void);
s32 McSave_ShowNoCard(void);
void McSave_DrawPromptBox(const char *text, s32 text_y, s32 char_count);
void McSave_DrawColoredPromptBox(const char *text, s32 text_y, s32 char_count);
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
void Movie_IdleThread(void);
void Movie_DebugPrint(char *message);
s32 save_ui_a_calc_accel_frames(f32 step, f32 target_dist);
s32 save_ui_a_signf(f32 value);
f32 save_ui_a_deg_to_rad(f32 deg);
void func_001C53D8(s8 *file_path);
s32 save_card_b_cd_read_header(s32 start_sector, void *header_buf);
s32 McSave_UpdateScreen(void);
s32 McSave_CheckDirectory(void);
s32 McSave_WatchPorts(void);
s32 McSave_CheckCard(void);
s32 McSave_PollCardInfo(void);
s32 func_001C2448(void);
s32 func_001C2B10(void);
s32 func_001C2BB8(void);
s32 func_001C3118(void);
s32 func_001C3980(void);
s32 func_001C3CF0(void);
s32 func_001C3EE8(void);
s32 func_001C4118(void);
s32 func_001C4240(void);
s32 func_001C4390(void);
s32 McSave_ShowNoSpace(void);
s32 McSave_UpdateUnformat(void);
s32 McSave_RunUnformat(void);
#endif
