#ifndef ER_GAME_CORE_H
#define ER_GAME_CORE_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/libcdvd.h"

/* One file of the CD archive (its table is read at boot): sector offset from the archive start
   and its length in sectors. */
typedef struct {
    u32 offset;
    u32 sectors;
} CdArchiveEntry;

/* The CD archive reader: the archive's first sector (sceCdlFILE at the start), the read mode,
   the entry being read (index + 1, 0 when idle), its sector count, the last entry finished and
   the destination buffer. */
typedef struct {
    sceCdlFILE file;
    sceCdRMode read_mode;
    s32 active_entry;
    s32 sector_count;
    s32 last_completed;
    void *read_buf;
} CdArchiveState;

typedef struct {
    u32 size;
    u32 offset;
    u8 pad_08[8];
} CommonArchiveEntry;

typedef struct {
    s32 total_size;
    s32 entry_count;
    u8 pad_08[8];
    CommonArchiveEntry entries[0];
} CommonArchiveHeader;

extern u8 common_archive_buf[];
extern u8 *common_archive_ptr;
extern CdArchiveState cd_archive_state;
extern CdArchiveEntry cd_archive_entries[];
extern u8 *stage_asset_buf_a;
extern u8 *stage_asset_buf_c;
extern u32 game_frame_counter;

/* The default layout of the memory pool arenas (Memory_ConfigureArenas can restore it). */
#define MEMORY_ARENA_MAIN_OFFSET 0x200000
#define MEMORY_ARENA_PRIMARY_SIZE 0x1000000
#define MEMORY_ARENA_MID_SIZE 0x80000
#define MEMORY_ARENA_TAIL_SIZE 0x280000

typedef struct MemoryArena {
    StageControl *stage_header; /* the loaded stage file, also stage_control */
    void *primary_base;
    u8 *tail_base;
    void *primary_cursor;
    u8 *tail_cursor;
    u32 *script_code; /* the stage's event script code (Script_InitVms) */
    u8 *tex_table; /* the stage texture table, uploaded when the stage loads */
    u8 *alt_tex_table; /* the stage texture table loaded but not uploaded with it */
    u8 *mid_base;
    u8 *vram_buf_b;
    u32 pad_28;
    u8 *icon_tex_buf;
    /* the stage model slot arrays, laid out one after the other when the stage loads */
    ModelInstance *model_slots;
    ModelInstance *prop_slots;
    ModelInstance *actor_slots;
    ModelInstance *item_slots;
    ModelInstance *linked_slots; /* the linked model of each model slot */
    u32 pad_44;
    ModelInstance *actor_linked_slots; /* the linked model of each actor slot */
} MemoryArena;

/* The in-game clock (6 words, saved whole). */
typedef struct GameClock {
    u8 pad_00[3];
    u8 hour; /* 0 to 23 */
    u8 minute;
    u8 second;
    u8 pad_06[2];
    u32 frames; /* game seconds since noon of day 0; counted up by TimeOfDay_Tick */
    u16 day;
    u8 pad_0E[2];
    u32 unk_10[2];
} GameClock;

typedef struct StageParams {
    s8 filter_collision_by_side;
    u8 pad_01[3];
    f32 shadow_height_range;
    f32 shadow_receiver_y_offset;
    s32 sky_y_offset;
    u8 pad_10[0x10];
} StageParams;

/* Where a stage prop or actor was placed (ActorInfo.placement_index picks the entry; saved with
   the game). */
typedef struct StagePlacement {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;
    s32 unk_20;
    u8 pad_24[0xC];
    u8 active;
    u8 pad_31[0x1F];
} StagePlacement;

extern StagePlacement stage_prop_placements[];
extern StagePlacement stage_actor_placements[];
/* Per stage, one bit per item model (StageControl.item_count): set once the item is taken. */
extern u8 stage_field_state_b[][16];
extern s32 current_stage_id;
/* the name of each stage as the status screens print it, 0x18 bytes per entry */
extern char stage_names[][0x18];
extern StageParams stage_params[100];
extern u8 stage_world_flags[];
extern StageEntitySpawnFlags stage_entity_spawn_flags;
extern f32 actor_distant_target[4];
extern MemoryArena memory_arena_work;
/* the memory pool and the offset and sizes its arenas are carved with */
extern u8 memory_pool_storage[];
extern u8 *memory_pool_base;
extern u8 *memory_main_pool_addr;
extern u8 *tex_preload_cursor;
extern u8 *tex_preload_limit;
extern u8 *memory_sub_cursor;
extern u32 memory_arena_main_offset;
extern u32 memory_arena_primary_size;
extern u32 memory_arena_mid_size;
extern u32 memory_arena_tail_size;
extern MemoryArena *memory_arena;
extern GameClock game_clock_state;
extern GameWork game_work_state;

void Boot_InitSubsystems(void);
void Boot_LoadCommonArchive(u8 *archive_buf);
void core_w29_a_set_packet_tex0_context2(ModelInstance *model, u8 *packet_data, s64 tex0);
void core_w32_d_reset_stage_and_spells(void);
void core_w32_d_noop_a(void);
void core_w32_d_noop_b(void);
void core_w32_d_load_stage_model_pair(void);
void core_w32_d_load_stage_model_slot_12(void);
void core_w33_h_apply_platform_delta(void);
void core_w33_h_decay_camera_recoil(void);
void core_w33_i_noop(void);
s32 core_w33_i_check_bone_player_hit(
        ModelInstance *actor, s32 bone_id, s32 mode, f32 radius, f32 height);
void core_w43_i_init_player_render(void);
void core_w43_i_reset_camera_vectors(void);
void core_w44_b_init_stage_resources(void);
void Memory_InitArenas(void);
void core_w44_b_draw_menu_overlay(void);
void core_w44_d_sync_slot_transforms(void);
void core_w45_d_drop_onto_triangle(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point);
void core_w45_d_cylinder_cylinder(
        f32 *base, f32 radius, f32 height, f32 *other_base, f32 other_radius, f32 other_height);
void core_w45_d_point_cylinder(f32 *point, f32 *origin, f32 radius_squared, f32 height);
void core_w45_h_test_point_capsule(f32 *point, f32 reach_squared, f32 *base, f32 *axis, f32 length);
void Debug_ClearPadFlag(void);
void Debug_PrintVector4(f32 *coords);
void Display_Init(void);
void Display_SwapMainBuffer(void);
void Display_SwapBuffers(void);
s32 McSave_RunUnformatLoop(void);
void GifDma_SendSprChain(u32 addr, u32 qwc);
void GifDma_SendNormal(u32 addr, u32 qwc);
void GifDma_SendChainWithTag(u32 addr, u32 qwc);
void TimeOfDay_Tick(void);
void TimeOfDay_UpdateLight(void);
void game_loop_a_set_spr_gif_tag(void);
void game_loop_a_send_vif1_light_packet(
        void *call_addr, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat);
void game_loop_a_send_vif1_matrix_packet(u32 call_addr, u32 ref_addr);
void game_loop_a_noop_a(void);
void game_loop_a_noop_b(void);
void game_loop_b_sphere_cylinder(f32 *base, f32 *centre, f32 radius, f32 height, f32 reach);
void game_loop_c_clear_effect_slots(void);
void game_loop_c_noop_a(void);
void game_loop_c_noop_b(void);
void game_loop_c_call_stage_hook(void);
void game_loop_c_noop_c(void);
void game_loop_c_noop_d(void);
void game_loop_c_set_render_masks(void);
void Actor_SetDistantTargets(void);
void Actor_RestoreCameraTargets(void);
void GameLoop_BeginFrame(void);
void stage_model_step_scroll_phase(ModelInstance *model);
void stage_model_wave_scroll_phase(ModelInstance *model);
void stage_model_draw_alt_pass(ModelInstance *model);
void *Stage_CheckArrayFile(const char *filename, void *buffer);
void stage_shift_overlay_queue(void);
void stage_clear_effect_slots(void);
s32 System_GuardCheckStubA(const char *filename, void *target);
s32 System_GuardCheckStubB(void);
void Boot_InitHardware(void);
void Boot_InitIopAndModules(void);
void Memory_CopyWords(void *dst, const void *src, s32 word_count);
void Memory_ZeroWords(void *dst, s32 word_count);
s32 Movie_PlayText0(void);
s32 Movie_PlayEndingStaff(void);
void Movie_UnusedStub(void);
void System_ClearWorkBuffers(void);
void Texture_PreloadArea(void);
void Timer_CountOverflow(void);
void Timer_Restart(void);
s32 Timer_GetTicks(void);
s32 Timer_Setup(u32 timer, s32 mode, s32 compare, void *handler);
void Ring_UpdateAccessoryFlags(void);
void Stage_DrawOpaqueModels(s32 stage_id);
void Stage_DrawTranslucentModelsAndOverlays(s32 stage_id);
void Stage_DrawActorShadows(void);
void Memory_ResetArenas(void);
void Memory_ConfigureArenas(s32 reset_defaults);
void func_00110C00(s32 hour, s32 minute, s32 second);
void Stage_SelectTextureTable(s32 table);
u8 *Stage_LoadLightAndFog(u8 *end);
void *Stage_AllocateModelSlots(void *base);
s32 func_00101F20(s32 skip_intro);
s32 CdArchive_RunLoadingScreen(void);
u8 *Stage_LoadFile(s32 stage_id, StageFile *file);
void Stage_BeginPlay(s32 stage_id);
void Stage_InitModelFromSpawn(ModelInstance *model, ActorInfo *info);
void Stage_CullModelsByArea(s32 stage_id);
ActorCtrl *Actor_FindNearestInRange(f32 *pos, f32 *out_pos, f32 range);
s32 CdArchive_ReadEntry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
#endif
