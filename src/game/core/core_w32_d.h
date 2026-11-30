/* Stage reset and stage model arena loading helpers. */
#ifndef ER_CORE_CORE_W32_D_H
#define ER_CORE_CORE_W32_D_H

#include "common.h"

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} CoreW32DCamera;

typedef struct {
    u8 pad_00[0x194]; /* 0x000 */
    s32 aura_timer_a; /* 0x194 */
    s32 aura_timer_b; /* 0x198 */
    s32 aura_timer_c; /* 0x19C */
    s32 aura_timer_d; /* 0x1A0 */
} CoreW32DRenderWork;

typedef struct {
    u8 spell_table_idx; /* 0x00 */
    u8 pad_01[0x0F];    /* 0x01 */
    u8 payload[0xF0];   /* 0x10 */
} CoreW32DSpellEntry;

typedef struct {
    s16 spell_id;    /* 0x00 */
    u8 pad_02[0x3E]; /* 0x02 */
} CoreW32DSpellDef;

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} CoreW32DModelSlot;

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u16 active_slots; /* 0x04 */
} CoreW32DStageControl;

typedef struct {
    u32 pad_00;       /* 0x00 */
    u8 *primary_base; /* 0x04 */
} CoreW32DMemoryArena;

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} CoreW32DActorSlot;

typedef void (*CoreW32DStageInitFunc)(void);

extern CoreW32DCamera game_camera;
extern CoreW32DRenderWork player_render_work;
extern CoreW32DActorSlot active_actor_slots[];
extern CoreW32DStageInitFunc stage_init_table[];
extern s32 current_stage_id;
extern CoreW32DMemoryArena *memory_arena;
extern s32 stage_model_slots;
extern s32 stage_actor_model_slots;
extern u8 *spell_entry_table;
extern u8 *spell_def_table;
extern CoreW32DStageControl *stage_control;
extern u32 D_01ADE260[];
extern u32 D_01ADE2E0[];

// match: s32 return preserves caller register allocation ($v1) in core_w32_d_reset_stage_and_spells
extern s32 Memory_ZeroWords(void *dst, s32 word_count);
extern u8 *func_001139C8(u8 *arena_ptr, CoreW32DModelSlot *slot);
extern void func_00119DF0(void);
extern void func_00121720(void);
extern s32 func_001220A0(void);
extern void func_0012A320(s32 stage_id);
extern void entity_w49_c_init_controllers(u16 active_slots, void *actor_slots, s32 model_slots);
extern void func_001BAE58(void);
extern s32 func_001BCE20(s32 param0, s32 param1);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);

void core_w32_d_reset_stage_and_spells(void);
void core_w32_d_noop_a(void);
void core_w32_d_noop_b(void);
void core_w32_d_load_stage_model_pair(void);
void core_w32_d_load_stage_model_slot_12(void);

#endif
