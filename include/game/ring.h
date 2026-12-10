#ifndef ER_GAME_RING_H
#define ER_GAME_RING_H

#include "common.h"

void ring_act_aura_noop(void);
void ring_act_bind_hold(void);
void ring_cast_b_snap_pos_to_ground(f32 *pos);
s32 ring_cast_c_snap_pos_to_ground(f32 *pos);
void ring_cast_c_spawn_random_spark(f32 *pos);
void ring_cast_c_snap_pos_floor(f32 *pos);
void ring_cast_d_spawn_ripple_rings(f32 *pos);
void ring_cast_d_spawn_shockwave_rings(f32 *pos);
void ring_cast_d_snap_pos_to_ground(f32 *pos);
s32 ring_cast_f_probe_max_height(void *probe_pos, f32 *out_max);
s32 ring_cast_h_snap_pos_to_ground_a(f32 *pos);
void ring_cast_h_snap_pos_to_ground_b(f32 *pos);
void ring_update_prompt_param(s32 slot_idx, s32 item_id, f32 scale);
void ring_format_item_code(s32 param0, s32 param1, s8 *suffix, s32 code_num);
void ring_draw_menu_prompts(void);
void ring_build_owned_list(void);
void ring_build_magic_list(void);
void ring_build_shop_list(s32 shop_idx);
void ring_build_magic_menu_entries(void);
void ring_format_accessory_name(void);
void ring_clear_menu_selection(void);
void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);
void ring_upload_256x64_texture(s32 tex_vram, void *tex_data);
void ring_load_category_desc(s32 category, s32 item_id);
void ring_load_ring_desc(s32 ring_id, void *dst);
void ring_load_magic_desc(s32 magic_id);
s32 func_0019F898(void);
void func_001A2528(f32 *pos, u32 timer, f32 scale);
void func_00197B28(void);
#endif
