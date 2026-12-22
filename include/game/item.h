#ifndef ER_GAME_ITEM_H
#define ER_GAME_ITEM_H

#include "common.h"
#include "actor.h"
#include "particle.h"

/* The item menu cursor's move from a start to a target position over a duration. */
typedef struct {
    s32 start_x;
    s32 start_y;
    s32 target_x;
    s32 target_y;
    s32 cur_x;
    s32 cur_y;
    s32 step;
    s32 duration;
} ItemCursorInterp;

extern ItemCursorInterp item_cursor_interp;
extern s32 menu_cursor_x;
extern s32 menu_cursor_y;
extern s32 menu_cursor_drawn_x;
extern s32 menu_cursor_drawn_y;
extern s32 D_0035C4E8;
/* The player's stock (signed counts, capped at 99 by Inventory_AddItem): items 0..199 and
   rings 200..299 by id; ring_owned_counts (game/ring.h) holds 300..499. The names are historical. */
extern s8 ring_icon_flags[16];
extern s8 item_icon_flags[128];

void Item_Use(s32 item_id);
void Inventory_AddItem(s32 item_id, s32 count);

/* One entry of the icon image table loaded with the font data: a 32x32 8-bit image and its
   16x16 32-bit palette. */
typedef struct {
    u8 pixels[32 * 32];
    u32 clut[16 * 16];
} IconImage;

typedef struct {
    u8 column;
    u8 row;
} FontPosition;

typedef struct {
    u8 trail;
    u8 lead;
} FontCode;

typedef struct {
    FontPosition positions[128 * 128];
    FontCode codes[1259];
} ItemFontMap;

/* The two 16 by 16 palettes precede the glyph rasters in the common archive's font file. */
typedef struct {
    u32 wide_palette[16 * 16];
    u32 narrow_palette[16 * 16];
    u8 wide_glyphs[30 * 42][24 * 24];
    u8 narrow_glyphs[77][16 * 24];
    u8 pad_B8E80[0x1180];
    u8 small_glyphs[30 * 42][16 * 16];
    ItemFontMap character_map;
} ItemFontData;

extern IconImage icon_images[];
extern ItemFontData *item_font_data;
extern ItemFontMap *item_font_map;

/* One item of item_info_table (common archive entry 6, 0x80 bytes per item id): its name and
   description. */
typedef struct {
    u8 use_kind;
    u8 consume_mode;
    u8 consume_chance; /* out of 256, when consume_mode is neither 0 (always) nor 1 (never) */
    u8 pad_03;
    char name[0x14];
    char desc[0x40];
    s32 amount;
    s32 amount2;
    u8 pad_60[0x20];
} ItemInfo;

/* One magic spell of magic_info_table (common archive entry 7, 0x80 bytes per magic id): two
   leading bytes (unk_00 is also the spell's palette index), its name and description. */
typedef struct {
    u8 unk_00;
    s8 level;
    u8 pad_02[2];
    char name[0x18];
    char desc[0x64];
} MagicInfo;

extern ItemInfo *item_info_table;
/* A copy of the ItemInfo of the item last used. */
extern ItemInfo item_used_info;
extern MagicInfo *magic_info_table;
extern char magic_level_labels[6][8];

typedef enum {
    FORGE_BEGIN = 0,
    FORGE_OPEN_SLOTS = 1,
    FORGE_CHOOSE_SLOT = 2,
    FORGE_CHOOSE_GEM = 3,
    FORGE_CONFIRM_CANCEL = 8,
    FORGE_CONFIRM_COMBINE = 9,
    FORGE_CLOSE_SLOTS = 10
} RingForgePhase;

/* The ring craft menu state (item_tex_state): its state, the fade-in timer, the texture buffers,
   eight step variables of the current state and the slot icon upload. */
typedef struct {
    s32 state;
    s16 gem_cursor;
    s16 fade_timer;
    s32 frame_count;
    u8 *magic_tex_buf;
    s16 vars[8];
    s32 timer;
    u8 *icon_tex_buf;
    s32 unk_28;
    s32 slot_idx;
    s32 upload_active;
    s32 backdrop_alpha;
    u8 pad_38[0x7C8];
} ItemTexState;

/* An item use the menu hands to the main loop (item_use_request, 0x40 bytes): the loop uses
   item_id through Item_Use on its next pass and clears the request. */
typedef struct {
    s16 pending;
    s16 item_id;
    u8 pad_04[0x3C];
} ItemUseRequest;

extern ItemTexState *item_tex_state;
extern ItemTexState D_002103B0;
extern ItemUseRequest item_use_request;
/* reached by absolute address in retail (no small-data access), so declared as arrays */
extern s32 D_00344A44[];
extern u8 D_00344A49[];

/* An item dropped by a killed enemy: its model (a copy of the stage item model with the same
   id), frames alive, slot number + 1 while in use (0: free) and kind (1: falls to the floor,
   bouncing). state[0] counts the bounces; fall holds the floor height, the fall speed and the
   sideways drift on x and z. */
typedef struct ItemDrop {
    ModelInstance *model;
    s32 timer;
    u16 active;
    u8 kind;
    u8 pad_0B[5];
    s32 state[4];
    f32 fall[4];
} ItemDrop;

typedef struct WeaponModelData {
    u8 flags;
    u8 sound_id;
    u8 tip_index;
    u8 bone_index;
    s16 hit_start;
    s16 hit_end;
    u8 pad_08[4];
    ActorAttack attack;
    u8 pad_3C[0xC4];
    u8 omd[0];
} WeaponModelData;

typedef struct {
    sceVu0FVECTOR points[2];
} WeaponTrailFrame;

typedef union {
    uptr addr;
    WeaponTrailFrame *ptr;
    f32 *point;
} WeaponTrailAddress;

extern WeaponTrailFrame *weapon_trail_frames;
extern ItemDrop item_drops[128];
extern ModelInstance item_drop_models[128];
/* the equipped weapon's model and the buffer its model file is read into */
extern ModelInstance equipped_weapon_model;
extern u8 *equipped_model_buf;

void ItemDrop_Spawn(s32 model_id, s32 kind, f32 *pos, f32 *rot);
void ItemDrop_ResetStage(s32 stage_id);
void ItemDrop_Update(void);
s32 func_00166BE8(s32 item_id);
void Menu_DrawScreenBorder(void);
void Menu_DrawPressureGauge(s32 level, s32 pos_x, s32 pos_y, s32 alpha);
s32 item_act_a_get_item_tier(s32 item_id);
void item_act_a_draw_window_title(s32 pos_x, s32 pos_y);
void item_act_a_draw_category_label(s32 tex_offset, s32 pos_x, s32 pos_y);
void item_act_a_draw_all_category_icons(s32 pos_x, s32 pos_y);
void item_act_a_draw_category_icon(s32 tex_offset, s32 pos_x, s32 pos_y);
void item_act_a_draw_item_icon(s32 mode, s32 icon_idx, s32 pos_x, s32 pos_y);
void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
void MenuBar_DrawShaded(s32 pos_x, s32 pos_y, s32 shade, s32 width, s32 highlight);
void MenuBar_DrawStyled(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style);
void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration);
void item_act_c_upload_slot_icon(void);
void item_act_c_clear_ring_slots(void);
void item_act_d_reset_menu_slots(void);
void item_act_d_draw_page_tabs(s32 page, s32 show_all);
void item_act_d_close_ring_menu(void);
void item_act_e_menu_top(void);
void item_act_e_menu_sub(void);
void item_act_f_set_digit_uv(f32 *tex_uv, u8 digit_char);
void item_act_g_draw_element_icon(
        s32 elem_idx, s32 pos_x, s32 pos_y, s32 depth_z, s32 shade, s32 alpha);
void item_act_g_play_cancel_sfx(s32 sfx_id);
void item_act_g_reset_cd_req(void);
void item_act_g_request_cd_read(s32 entry_id, void *dst_buf);
s32 item_act_g_poll_cd_read(void);
void item_act_g_noop_a(void);
void item_act_g_noop_b(void);
void item_act_g_interp_point(ItemCursorInterp *interp);
void MenuCursor_Draw(void);
void item_act_h_reset_font_state(void);
void item_act_h_init_font_data(ItemFontData *font);
void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags);
void item_act_h_upload_small_glyph(s32 glyph_idx, s32 load_clut);
void IconImage_Upload(s32 icon_id, s32 mode);
void Hud_DrawSmallTextWithColor(s32 pos_x, s32 pos_y, const char *text, s32 color);
void Hud_DrawSmallTextWithAlpha(s32 pos_x, s32 pos_y, const char *text, s32 alpha);
void menu_spell_noop_a(void);
s32 menu_spell_return_zero(void);
void menu_spell_noop_b(void);
void Sound_FreeExtraVoiceAndReset(void);
void Sound_FadeOutAndStopAll(void);
void Sound_InitAudioSystem(void);
void Sound_StepAndPollBgm(void);
void Sound_BeginBgmFadeOut(void);
void Sound_ResetSpuAndReinit(void);
void Sound_PlayStreamedChunk(s32 table_row);
void Sound_StartStreamSlot(s32 table_row, s32 table_col);
void Sound_ResumeStream(void);
void Sound_StopStream(void);
void Sound_InitSePointers(void);
void Sound_ClearSeVoiceSlots(void);
void Sound_ForceFadeAllSeVoices(void);
void Sound_StopAllSeVoices(void);
s32 Sound_ScaleSeVolume(s32 volume);
void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);
void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y);
void Sound_LoadEffectVoiceBank(void);
void item_w29_c_load_stage_data(void *dst_buf, s32 stage_id);
void item_w29_c_init_stage_model(ModelInstance *model, void *model_buf, s32 anim_slot);
void item_w44_c_copy_block64(void *src, void *dst);
s32 Model_FindActivePart(ModelInstance *model);
s32 item_w44_h_poll_menu_choice(s32 mode);
void item_w44_h_set_label_text(s32 slot_idx, const s8 *text);
void item_w44_h_format_label_text(s32 slot_idx, const char *text);
void item_w44_h_draw_panel_default(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
void item_w44_h_clear_icon_flag(void);
void item_w44_h_set_icon_flag(void);
void item_w44_h_draw_footer_icons(s32 mode);
void item_w44_h_update_particles(void);
void MenuText_DrawString(s32 pos_x, s32 pos_y, char *str, s32 color, s32 scale);

/* The spell colours (RGB, 0-255) menu_spell_get_palette_color scales, by palette index. */
extern Vec4 D_0034BFB0[];

void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
ActorCtrl *Spell_FindAimedActor(f32 *out_dist);
s32 menu_spell_move_3d(Spell *spell);
s32 menu_spell_move_ground(Spell *spell);
s32 menu_spell_move_gravity(Spell *spell);
s32 Spell_SteerToTarget(Spell *spell);
s32 menu_spell_apply_actor_damage(Spell *spell, ActorCtrl *actor_slot, f32 power_scale);
s32 menu_spell_apply_player_damage(Spell *spell, ActorCtrl *attacker, f32 power_scale);
void menu_spell_clear_extra(Spell *spell);
Spell *menu_spell_find_matching_slot(Spell *spell);
s32 Spell_CheckInView(Spell *spell, f32 *out_dist);
s32 Spell_CheckHits(Spell *spell, s32 hit_flag, f32 scale);
void menu_spell_bind_owner(Spell *spell);
Spell *Spell_FindNearestOfTeam(Spell *self, f32 *pos, s32 team, f32 *out_dist);
void item_w44_c_aim_effect_xz(Particle *particle, f32 *target_pos);
#endif
