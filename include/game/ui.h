#ifndef ER_GAME_UI_H
#define ER_GAME_UI_H

#include "common.h"
#include "actor.h"

/* One image of the UI image block (common archive entry 1): its size and where its texels and
   CLUT start in the image data that follows the headers. */
typedef struct {
    s16 width;
    s16 height;
    s32 image_offset;
    s32 clut_offset;
    u8 pad_0C[4];
} UiImageHeader;

/* The UI image block: 128 headers, then the image data. */
typedef struct {
    UiImageHeader headers[128];
    u8 data[0];
} UiImageBlock;

/* A list menu window (effect_config_menus[n]): up to eight labelled entries, the window's
   position, the per-entry cursor positions and the selected entry. */
typedef struct {
    s8 item_count;
    s8 open_frames;
    s16 width;
    s16 start_x;
    s16 start_y;
    s16 pos_x;
    s16 pos_y;
    s32 flags;
    char labels[8][0x50];
    s32 state;
    s16 cur_x[8];
    s16 cur_y[8];
    s32 timer;
    s32 selected;
    s32 close_req;
    s8 sfx_ids[8];
} ListMenu;

/* The ring select bar of the game screen: shown while `timer` counts down, naming the spell of
   the equipped ring in `slot`. */
typedef struct {
    s32 timer;
    s32 slot;
    u8 pad_08[0x18];
} RingSelectBar;

/* One line of the game screen's message list (hud_messages[32]): shown while `timer` counts
   down, fading in over 16 frames and out once `fading_out` is set; `color` is its text colour
   (three hex digits of the font's colour escape). */
typedef struct {
    s32 active;
    s32 timer;
    s32 color;
    s32 fade;
    s32 fading_out;
    u8 pad_14[0xC];
    char text[0xE0];
} HudMessage;

/* The message window a script command opens: `state` 0 closed, 1 opening, 2 closing, 3 open;
   `entries` holds `entry_count` commands (top half the kind, bottom half its value) that the
   window steps through, `entry` the current one; `style` keeps the frame style in its top
   byte and the advance mode in its bottom byte. */
typedef struct {
    s32 state;
    s32 entry_count;
    s16 style;
    s16 hold_frames;
    s16 entry;
    s16 frames;
    s16 wait;
    s16 open_size;
    s16 delay;
    s16 speed;
    s16 alpha;
    s16 fade_state;
    u8 pad_1C[0x24];
    u32 entries[0x100];
} MessageWindow;

/* One particle of the menu particle pool (0x800 entries): position, colour with the alpha
   last, the pool slot + 1 while active, its kind (index into the init and step tables), the
   frames left, and its velocity or target point. */
typedef struct {
    f32 pos[4];
    s32 color[4];
    s32 active_id;
    s32 type;
    s32 timer;
    u8 pad_2C[0x24];
    f32 vel[4];
    u8 pad_60[0x30];
} MenuParticle;

extern ListMenu effect_config_menus[];
/* the element names the status panels print beside the element powers */
extern char elem_names[8][16];
extern RingSelectBar ring_select_bar;
extern HudMessage hud_messages[32];
extern MessageWindow message_window;
extern s32 hud_hp_flash_timer;
extern char D_0035C340[];
extern s32 menu_key_repeat_frames;
extern s32 D_0035B844;
extern s32 D_003468DC[];
extern UiImageHeader *ui_image_headers[128];
extern u8 *ui_image_data;
/* the memory card port the load/save menu works on (0 slot 1, 1 slot 2) */
extern s32 mc_menu_port;
/* the names of the four button layouts of the controller configuration screen */
extern char button_config_names[4][0x40];
/* frame counter of the memory card access icon: turns its diamond and pulses its bar */
extern s32 mc_access_icon_frame;

void ui_menu_effect_noop_a(void);
void ui_menu_effect_noop_b(void);
f32 ui_menu_effect_sin_acos_a(f32 value);
s32 ui_menu_effect_probe_max_a(void *probe_pos, f32 *out_max);
f32 ui_menu_effect_sin_acos_b(f32 value);
s32 ui_menu_effect_probe_max_b(void *probe_pos, f32 *out_max);
void ui_menu_effect_calc_radial_offset(s32 slot_index, s32 step, f32 *out_vec);
s32 ui_menu_effect_probe_bounds(Spell *spell, f32 *out_scale);
f32 ui_menu_effect_sin_acos_c(f32 value);
s32 ui_menu_effect_probe_max_c(void *probe_pos, f32 *out_max);
void ui_menu_effect_step_back_by_rot(f32 *pos, f32 *rot);
s32 CdArchive_PollSync(void);
s32 CdArchive_UpdateRead(void);
void CdArchive_WaitAll(void);
/* Puts text in a free slot of the 32 on-screen message slots. */
void McSave_InitWork(s32 port, s32 mode);
void func_001694A0(s32 pos_x, s32 mode);
void func_0016C2D8(s32 kind, s32 id, s32 pos_x, s32 pos_y, s32 mode);
void func_00168E28(s32 pos_x, s32 pos_y, s32 stereo_alpha, s32 mono_alpha);
void func_0016D7A8(s32 row, s32 pos_x, s32 pos_y, s32 level);
void func_0016DFF8(s32 pos_x, s32 pos_y, s16 *elem_power);
void McSave_DrawAccessIcon(s32 pos_x, s32 pos_y, s32 mode);
void RingMenu_UpdateMainList(void);
void StatusMenu_ShowDetail(void);
void MagGemMenu_Update(void);
void RingMenu_UpdateEquipList(void);
void ItemsMenu_Update(void);
void RingsMenu_Update(void);
void WeaponsMenu_Update(void);
void OptionsMenu_Update(void);
void SoundMenu_Update(void);
void ControllerMenu_Update(void);
void LoadMenu_PickCard(void);
void LoadMenu_Run(void);
void SaveMenu_PickCard(void);
void SaveMenu_Run(void);
void *ShopMenu_Init(s32 shop_idx, void *buffer);
s32 ShopMenu_Run(void);
s32 McSave_RequestCardInfo(void);
void ui_w28_j_draw_pulse_yellow(s32 enabled);
void ui_w28_j_draw_pulse_magenta(s32 enabled);
void ui_w34_j_noop_a(void);
void ui_w34_j_noop_b(void);
void ui_w34_j_noop_c(void);
void ui_w34_j_noop_d(void);
void ui_w34_j_noop_e(void);
void ui_w34_j_noop_f(void);
void ui_w34_j_noop_g(void);
void ui_w34_j_noop_h(void);
void ui_w34_j_noop_i(void);
void ui_w34_j_noop_j(void);
void ui_w34_j_noop_k(void);
void ui_w34_j_noop_l(void);
void ui_w35_e_noop_a(void);
void ui_w35_e_noop_b(void);
void ui_w35_e_noop_c(void);
void ui_w35_e_noop_d(void);
void ui_w35_e_noop_e(void);
void ui_w35_e_noop_f(void);
void ui_w35_e_noop_g(void);
void ui_w35_e_noop_h(void);
void ui_w35_e_noop_i(void);
void ui_w35_e_noop_j(void);
void ui_w35_e_noop_k(void);
void ui_w35_e_noop_l(void);
void ui_w35_e_noop_m(void);
void ui_w35_e_noop_n(void);
void Ui_InitImageTable(UiImageBlock *block);
void func_00166CD0(void);
void StatusPanel_DrawClock(s32 x, s32 y);
void StatusPanel_DrawElementPowers(s32 pos_x, s32 pos_y, s32 width, s32 preview);
void func_0016C760(s32 pos_x, s32 pos_y, s32 lit);
void func_0016C9A0(void);
void func_0016C9F0(void);
void *func_0016E638(u8 *icon_tex_buf, void *buffer);
void func_0016E180(s32 page);
s32 func_0016E7C8(void);
void func_0016E910(void);
void func_0016EBF8(void);
void func_0016FB60(void);
void func_0016FD70(void);
void func_00170AC0(void);
void func_00170D18(void);
s32 ListMenu_Update(s32 mode, s32 param1);
void func_00177858(s32 pos_x, s32 pos_y, const char *text);
void func_00178028(s32 pos_x, s32 pos_y, const char *text);
void func_0017ADC0(s32 x, s32 y, s32 width, s32 height, s32 color, s32 alpha);
void func_0017B000(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi);
void func_0017B380(s32 *rgba0, s32 *rgba1, s32 *rgba2, s32 *rgba3, s32 (*coords)[4], u64 prim,
        f32 *tex_uv, u32 tex0_hi);
void func_00167B20(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
void ListMenu_Open(s32 menu_id, s32 selected);
void func_0016AB80(s32 pos_x, s32 pos_y, s32 image, s32 frame, s32 alpha);
void func_0016ACF0(s32 pos_x, s32 pos_y, s32 image, s32 frame, s32 alpha);
void func_00167410(s32 level, s32 pos_x, s32 pos_y, s32 alpha);
void UiOption_DrawChoice(s32 lower_half, s32 pos_x, s32 pos_y, s32 alpha);
void UiPanel_DrawBackground(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
s32 func_00166A60(s32 ring_id);
void func_00175DD8(s32 x, s32 y, s32 color, s32 width, s32 style, s32 alpha);
s32 ui_w29_g_sync_actor_model_flag(ActorCtrl *slot);
void ui_w29_g_reset_actor_and_update_range(ActorCtrl *slot, ModelInstance *actor);
void ui_menu_effect_clear_active_flag(Spell *spell);
s32 ui_menu_effect_check_target_flag40(Spell *spell);
s32 ui_menu_effect_check_target_flag20(Spell *spell);
s32 ui_menu_effect_has_active_sibling(Spell *spell);
u64 ui_menu_effect_check_target_flag80(Spell *spell);
void ui_menu_effect_aim_player_bones(Spell *spell);
s32 ui_menu_effect_is_above_ground(Spell *spell, f32 *out_pos);
s32 ui_menu_effect_snap_to_ground(Spell *spell, f32 *out_pos);
void ui_menu_effect_spawn_core_orb(Spell *spell);
void ui_menu_effect_pulse_core_orb(Spell *spell);
void ui_menu_effect_calc_pulse_scale(Spell *spell, f32 *out_scale);
void ui_panel_a_release_effect(Spell *spell);
void ui_panel_a_update_shield_b(Spell *spell);
void ui_panel_a_init_flame_orb(Spell *spell);
void ui_panel_a_step_flame_orb(Spell *spell);
void ui_panel_a_init_bolt(Spell *spell);
void ui_panel_b_bolt_a_init(Spell *spell);
void ui_panel_b_bolt_a_update(Spell *spell);
void ui_panel_b_bolt_b_init(Spell *spell);
void ui_panel_b_bolt_b_update(Spell *spell);
void ui_panel_b_bolt_c_init(Spell *spell);
void ui_panel_b_bolt_c_update(Spell *spell);
void ui_panel_c_init_wind_blade(Spell *spell);
void ui_panel_c_step_wind_blade(Spell *spell);
void ui_panel_c_init_tornado(Spell *spell);
void ui_panel_c_dispatch_tornado(Spell *spell);
void ui_panel_c_init_cyclone(Spell *spell);
void ui_panel_c_dispatch_cyclone(Spell *spell);
void ui_panel_c_init_gale(Spell *spell);
void ui_panel_c_dispatch_gale(Spell *spell);
void ui_panel_d_init_meteor(Spell *spell);
void func_001B9AF8(Spell *spell);
void ui_panel_d_advance_pos(Spell *spell);
void ui_panel_d_init_spark_burst(Spell *spell);
void ui_panel_d_init_pillar(Spell *spell);
void ui_panel_d_update_pillar(Spell *spell);
void ui_panel_d_init_core_orb(Spell *spell);
void ui_panel_d_update_core_orb(Spell *spell);
void ui_w32_f_spell_a_init(Spell *spell);
void ui_w32_f_spell_a_update(Spell *spell);
void ui_w32_f_spell_b_init(Spell *spell);
void ui_w35_e_ring_b_init(Spell *spell);
void ui_w35_e_ring_b_update(Spell *spell);
s32 ui_w36_j_spell_spawn_impact(Spell *spell);
s32 ui_w36_j_spell_align_to_target(Spell *spell);
void StatusPanel_DrawStatBadge(s32 stat, s32 pos_x, s32 pos_y);
void StatusPanel_DrawStats(s32 pos_x, s32 pos_y);
s32 StatusPanel_PickStatColor(s32 value);
void UiBorder_DrawHLine(s32 pos_x, s32 pos_y, s32 width, s32 alpha);
void UiBorder_DrawVLine(s32 pos_x, s32 pos_y, s32 height);
void func_00179AE8(s32 small);
void RingSelectBar_Show(void);
void HudMessage_Add(const char *text, s32 color);
void HudMessage_AddPrefixed(const char *text, s32 color);
void HudMessage_Update(void);
void Hud_Reset(void);
void Hud_ClearOverlays(void);
void RingCharge_Update(void);
void MenuParticle_StepDrift(MenuParticle *particle);
void MenuParticle_DrawAll(void);
s32 func_001765B0(s32 delay);
void func_001789C8(s32 pos_x, s32 pos_y, s32 frame);
void func_00179B30(s32 style);
s32 MessageWindow_Update(void);
#endif
