/* Memory card save/load UI, save buffer unpacking, and movie playback helpers. */
#ifndef SAVE_SAVE_OPS_H
#define SAVE_SAVE_OPS_H

#include "common.h"
#include "gfx/movie.h"

typedef struct {
    u32 clock_state[6]; /* 0x0000 */
    u8 pad_0018[0x08]; /* 0x0018 */
    u32 render_work[0x80]; /* 0x0020 */
    u32 game_work[0x140]; /* 0x0220 */
    u32 field_state_a[0x640]; /* 0x0720 */
    u32 field_state_b[0x190]; /* 0x2020 */
    u32 field_state_c[0x320]; /* 0x2660 */
    u32 camera_anchor[0x10]; /* 0x32E0 */
    u32 map_state_a[0x1400]; /* 0x3320 */
    u32 map_state_b[0x1400]; /* 0x8320 */
    u32 item_flags_a[4]; /* 0xD320 */
    u32 item_flags_b[0x20]; /* 0xD330 */
    u32 ring_counts[0x20]; /* 0xD3B0 */
    u32 magic_levels[0x10]; /* 0xD430 */
    u8 pad_D470[0x138F]; /* 0xD470 */
    s8 valid; /* 0xE7FF */
} SavePackBuffer;

typedef struct {
    f32 vec0[4]; /* 0x00 */
    f32 vec1[4]; /* 0x10 */
    s32 active_flag; /* 0x20 */
    u8 pad_24[0x1C]; /* 0x24 */
} SaveCameraAnchor;

typedef struct {
    u32 base; /* 0x00 */
    u32 current; /* 0x04 */
    u32 limit; /* 0x08 */
} MovieArenaBounds;

typedef struct {
    void *idle_stack; /* 0x00 */
    void *video_stack; /* 0x04 */
    u8 *mpeg_work; /* 0x08 */
    u8 *audio_buf; /* 0x0C */
    u8 *stream_data; /* 0x10 */
    MovieDmaTag *stream_tags; /* 0x14 */
    MovieOutPicture *out_data; /* 0x18 */
    MovieOutTag *out_tag; /* 0x1C */
    MovieTimeStamp *stamps; /* 0x20 */
    u32 unk_24; /* 0x24 */
    MovieReadBuffer *read_buf; /* 0x28 */
} MovieWorkBuffers;

extern const s8 D_003567F0[];
extern const s8 D_00356810[];
extern const s8 D_00356850[];
extern const s8 D_00356860[];
extern const s8 D_00356878[];
extern s32 pad_buttons_pressed;
extern u32 stage_world_flags[];
extern u32 stage_field_state_b[];
extern u32 stage_entity_spawn_flags[];
extern SaveCameraAnchor save_camera_anchor;
extern u32 stage_prop_placements[];
extern u32 stage_actor_placements[];
extern u32 ring_icon_flags[];
extern u32 item_icon_flags[];
extern u32 ring_owned_counts[];
extern u32 magic_level_table[];
extern MovieArenaBounds movie_arena_bounds;
extern MovieWorkBuffers movie_work_buffers;
extern s8 D_00356940[];
extern const s8 D_00356950[];
extern s32 movie_main_thread_id;
extern s32 movie_file_fd;
extern s32 movie_file_size;
extern s32 movie_playback_result;
extern const s8 D_00356978[];
extern s32 D_0035C3C8;
extern s32 D_0035C3CC;
#endif
