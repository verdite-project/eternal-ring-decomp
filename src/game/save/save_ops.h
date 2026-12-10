/* Memory card save/load UI, save buffer unpacking, and movie playback helpers. */
#ifndef SAVE_SAVE_OPS_H
#define SAVE_SAVE_OPS_H

#include "common.h"
#include "game/item.h"
#include "gfx/movie.h"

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

extern const char D_003567F0[];
extern const char D_00356810[];
extern s32 pad_buttons_pressed;
extern u32 stage_world_flags[];
extern u32 stage_entity_spawn_flags[];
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
