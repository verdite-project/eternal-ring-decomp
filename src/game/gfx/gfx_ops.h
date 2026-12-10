/* Stage model visibility, UV scrolling, and particle helpers. */
#ifndef ER_GFX_GFX_OPS_H
#define ER_GFX_GFX_OPS_H

#include "common.h"
#include "sdk/libvu0.h"

typedef struct {
    f32 vec[4];
} __attribute__((aligned(16))) GfxVec4;

typedef struct {
    u8 pad_00[0x5A];
    u8 flags_5a;
} GfxSubFlagObj;

typedef struct {
    sceVu0FMATRIX mat;
    u8 pad_40[0x39];
    u8 flag_79;
    u8 pad_7a[0x26];
} GfxModelPartNode;

typedef struct {
    u16 model_type;
    u16 flags;
    u16 part_count;
    u8 pad_06[6];
    GfxSubFlagObj *sub_flag;
    u8 pad_10[0x80];
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;
    sceVu0FVECTOR scale;
    u8 pad_c0[0x20];
    GfxModelPartNode *part_nodes;
    u8 pad_e4[6];
    u16 flags2;
    u8 *omd_packet_end;
    u8 pad_f0[0x90];
} GfxModelSlot;

typedef struct {
    u16 slot_count;
    u16 prop_count;
    u16 active_slots;
} GfxStageControl;

typedef struct {
    u8 pad_00[0x319];
    u8 trigger_flag;
} GfxWorldFlags;

extern f32 sin_cos_table[];
extern s32 D_001FF52C[];
extern s8 D_001FFAA9[];
extern s16 D_001FFB02[];
extern u32 stage_world_flags[];
extern s32 D_0024889C[];
extern const GfxVec4 D_00354390;
extern const GfxVec4 D_003543A0;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern GfxStageControl *stage_control;

extern u8 *func_001139C8();
extern void func_001152D8(GfxModelSlot *slot, u8 *packet_end, s32 limit, f32 step);
extern void func_00115408(GfxModelSlot *slot, u8 *packet_end, s32 limit, f32 step);
extern void func_00115700(GfxModelSlot *slot, u8 *packet_end, GfxVec4 *color);
extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void func_001BBD78(s32 sound_id);
void gfx_enable_stage_model_groups(void);
void gfx_enable_stage_model_range(void);
void gfx_trigger_scene_subflag_group(void);
void gfx_reset_all_model_colors(void);
void gfx_set_primary_subflag(void);
void gfx_alloc_stage_slot_14700(void);
void gfx_mark_special_prop_models(void);
void gfx_hide_stage_prop_parts(void);
void gfx_spawn_stage_particles_c(void);
void gfx_stage_nop_a(void);
void gfx_stage_nop_b(void);
void gfx_update_ambient_lightning(void);
void gfx_rotate_stage_gears(void);
void gfx_stage_nop_c(void);
void gfx_update_pendulum_stage(void);
void gfx_scroll_stage_slot_14700(void);
#endif
