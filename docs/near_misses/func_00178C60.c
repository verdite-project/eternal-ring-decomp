/*
 * func_00178C60 (0x178C60): near 514 of 901.
 * First full draft, kept for reference; not part of the build. Needs
 * func_00178C60.headers.diff.
 */
#include "common.h"

#include "sdk/eeregs.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/ui.h"
extern s32 D_0035C33C;
extern s32 D_0035C544;
extern s32 D_0035C548;
extern void func_0017A300(void);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text, ...);
#include "sdk/eekernel.h"
/* The string literals of the retail function, left out here: write each back as
   the literal it stands for, in the order of first use, when trying the draft. */
extern const char HUD_DIGITS_FORMAT[];
extern const char HUD_RING_LABEL[];

void func_00178C60(void) {
    s32 corner_x[4];
    s32 corner_y[4];
    s32 rgba[4];
    s32 coords[2][4];
    s32 quad[4][4];
    f32 tex_uv[4];
    char digits[16];
    f32 delta[4];
    s32 alpha;
    f32 yaw;
    f32 dist;
    s32 threat;
    s32 level;
    u32 phase;
    s32 pulse;
    s32 pct;
    s32 charge;
    s32 width;
    s32 i;
    s32 x;
    char *p;
    ActorCtrl *slot;

    alpha = 0x80 - (game_work_state.gauge_fade << 7) / 100;
    yaw = game_camera.rot[1];
    corner_x[0] = sinf(5.497787f - yaw) * 22.627417f;
    corner_y[0] = cosf(5.497787f - yaw) * 11.313708f;
    corner_x[1] = sinf(3.9269907f - yaw) * 22.627417f;
    corner_y[1] = cosf(3.9269907f - yaw) * 11.313708f;
    corner_x[2] = sinf(0.7853981f - yaw) * 22.627417f;
    corner_y[2] = cosf(0.7853981f - yaw) * 11.313708f;
    corner_x[3] = sinf(2.3561945f - yaw) * 22.627417f;
    corner_y[3] = cosf(2.3561945f - yaw) * 11.313708f;
    FlushCache(0);
    if (game_work_state.cam_anchor_flag_a == 0 && game_work_state.menu_request == 0) {
        HudMessage_Update();
        func_0017A300();
        GsState_SetAlpha(0, 1, 0, 1, 0, 1);
        coords[0][0] = 0x6BC0;
        coords[0][1] = 0x7920;
        rgba[2] = 0x70;
        tex_uv[3] = 0.999f;
        coords[1][0] = 0x7BC0;
        coords[1][1] = 0x7D20;
        coords[1][2] = 0x124F7F0;
        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[3] = alpha;
        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.0f;
        tex_uv[2] = 0.999f;
        coords[0][2] = 0x124F7F0;
        coords[0][3] = 0;
        coords[1][3] = 0;
        func_00178700(rgba, coords, 0x4007F885E1313980ULL, tex_uv, 0x302B4000, 1);
        phase = game_frame_counter & 0x3F;
        if (phase < 0x20) {
            pulse = phase + 0x10;
        } else {
            pulse = 0x50 - phase;
        }

        rgba[1] = pulse + 0x50;
        rgba[2] = pulse;
        rgba[0] = pulse;
        threat = 0;
        for (i = 0; i < stage_control->active_slots; i++) {
            slot = &active_actor_slots[i];
            if (slot->entity_id == 0 || (slot->actor->flags & 4) || (slot->actor->flags & 1)) {
                continue;
            }

            Vector_Subtract(delta, slot->actor->pos, game_camera.pos);
            dist = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            if (!(1600.0f < dist)) {
                threat += (s32)(1600.0f - dist) / 16;
            }
        }

        if (threat > 240) {
            level = 0x50;
        } else {
            level = threat / 3;
        }

        rgba[0] += (level > 40) ? (level - 40) * 3 : 0;
        rgba[1] += (level > 40) ? 40 - level : 0;
        rgba[2] += (level < 40) ? (40 - level) * 2 : 0;

        quad[0][0] = (corner_x[0] + 0x6E8) * 16;
        quad[0][1] = (corner_y[0] + 0x7A5) * 16;
        quad[0][2] = 0x124F800;
        quad[0][3] = 0;
        quad[1][0] = (corner_x[1] + 0x6E8) * 16;
        quad[1][1] = (corner_y[1] + 0x7A5) * 16;
        quad[1][2] = 0x124F800;
        quad[1][3] = 0;
        quad[2][0] = (corner_x[2] + 0x6E8) * 16;
        quad[2][1] = (corner_y[2] + 0x7A5) * 16;
        quad[2][2] = 0x124F800;
        quad[2][3] = 0;
        quad[3][0] = (corner_x[3] + 0x6E8) * 16;
        quad[3][1] = (corner_y[3] + 0x7A5) * 16;
        quad[3][2] = 0x124F800;
        quad[3][3] = 0;
        tex_uv[0] = 0.75f;
        tex_uv[1] = 0.5f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        rgba[3] = alpha;
        func_0017B000(rgba, quad, 0x4007F9059D30BA00ULL, tex_uv, 0x200000);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        if (game_work_state.max_mp > 0) {
            rgba[0] = 0x25;
            rgba[1] = 0x2B;
            rgba[2] = 0x17;
            rgba[3] = alpha;
            coords[0][0] = 0x71C0;
            coords[0][1] = 0x7BA0;
            coords[0][2] = 0x124F800;
            coords[0][3] = 0;
            coords[1][0] = 0x79C0;
            coords[1][1] = 0x7BF0;
            coords[1][2] = 0x124F800;
            coords[1][3] = 0;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.1875f;
            func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
            rgba[0] = 0x6F;
            rgba[1] = 0x80;
            rgba[2] = 0x44;
            rgba[3] = alpha;
            coords[0][0] = 0x71C0;
            coords[0][1] = 0x7BA0;
            coords[0][2] = 0x124F810;
            coords[0][3] = 0;
            coords[1][0] = ((game_work_state.cur_mp << 7) / game_work_state.max_mp + 0x71C) * 16;
            coords[1][1] = 0x7BF0;
            coords[1][2] = 0x124F810;
            coords[1][3] = 0;
            func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        }

        if (D_0035C33C == 9999) {
            D_0035C33C = game_work_state.cur_hp;
        } else if (D_0035C33C != game_work_state.cur_hp) {
            D_0035C544 = D_0035C33C;
            D_0035C548 = 1;
        }

        rgba[0] = 0x2C;
        rgba[1] = 0x28;
        rgba[2] = 0x16;
        rgba[3] = alpha;
        coords[0][0] = 0x71C0;
        coords[0][1] = 0x7B20;
        coords[0][2] = 0x124F800;
        coords[0][3] = 0;
        coords[1][0] = 0x79C0;
        coords[1][1] = 0x7B70;
        coords[1][2] = 0x124F800;
        coords[1][3] = 0;
        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.0f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.1875f;
        func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        if (D_0035C548 != 0) {
            rgba[0] = 0x85 - D_0035C548 * 0x59 / 64;
            rgba[1] = 0x77 - D_0035C548 * 0x4F / 64;
            rgba[2] = 0x43 - D_0035C548 * 0x2D / 64;
            rgba[3] = alpha;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.1875f;
            coords[0][0] = ((game_work_state.cur_hp << 7) / game_work_state.max_hp + 0x71C) * 16;
            coords[0][1] = 0x7B20;
            coords[0][2] = 0x124F810;
            coords[0][3] = 0;
            coords[1][0] = ((D_0035C544 << 7) / game_work_state.max_hp + 0x71C) * 16;
            coords[1][1] = 0x7B70;
            coords[1][2] = 0x124F810;
            coords[1][3] = 0;
            func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
            D_0035C548++;
            if (D_0035C548 >= 0x40) {
                D_0035C548 = 0;
            }
        }

        rgba[0] = 0x85;
        rgba[1] = 0x77;
        rgba[2] = 0x43;
        rgba[3] = alpha;
        coords[0][0] = 0x71C0;
        coords[0][1] = 0x7B20;
        coords[0][2] = 0x124F810;
        coords[0][3] = 0;
        coords[1][0] = ((game_work_state.cur_hp << 7) / game_work_state.max_hp + 0x71C) * 16;
        coords[1][1] = 0x7B70;
        coords[1][2] = 0x124F810;
        coords[1][3] = 0;
        func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        rgba[2] = 0x70;
        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[3] = alpha;
        if (game_work_state.max_mp != 0) {
            pct = game_work_state.cur_mp * 100 / game_work_state.max_mp;
        } else {
            pct = 0;
        }

        if (pct < 50) {
            rgba[1] = 0x70;
            rgba[2] = 0x20;
            rgba[0] = 0x70;
            rgba[3] = alpha;
        }

        if (pct < 20) {
            rgba[0] = 0x70;
            rgba[1] = 0x20;
            rgba[2] = 0x18;
            rgba[3] = alpha;
        }

        sprintf(digits, HUD_DIGITS_FORMAT, game_work_state.cur_mp);
        p = digits;
        x = 0x78A0;
        for (i = 2; i >= 0; i--) {
            if (*p != ' ') {
                item_act_f_set_digit_uv(tex_uv, *p);
                coords[0][0] = x;
                coords[0][1] = 0x7B60;
                coords[0][2] = 0x124F820;
                coords[0][3] = 0;
                coords[1][0] = x + 0x100;
                coords[1][1] = 0x7C20;
                coords[1][2] = 0x124F820;
                coords[1][3] = 0;
                func_00178700(rgba, coords, 0x4007F9059D30BA00ULL, tex_uv, 0x302B4000, 1);
            }

            x += 0x100;
            p++;
        }

        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[2] = 0x70;
        rgba[3] = alpha;
        pct = game_work_state.cur_hp * 100 / game_work_state.max_hp;
        if (pct < 50) {
            rgba[2] = 0x20;
        }

        if (pct < 20) {
            rgba[0] = 0x70;
            rgba[1] = 0x20;
            rgba[2] = 0x18;
        }

        if (hud_hp_flash_timer != 0) {
            hud_hp_flash_timer--;
            if ((hud_hp_flash_timer & 3) == 0) {
                rgba[0] = 0xF0;
                rgba[1] = 0x60;
                rgba[2] = 0x60;
            }
        }

        sprintf(digits, HUD_DIGITS_FORMAT, game_work_state.cur_hp);
        p = digits;
        x = 0x78A0;
        for (i = 2; i >= 0; i--) {
            if (*p != ' ') {
                item_act_f_set_digit_uv(tex_uv, *p);
                coords[0][0] = x;
                coords[0][1] = 0x7AD0;
                coords[0][2] = 0x124F820;
                coords[0][3] = 0;
                coords[1][0] = x + 0x100;
                coords[1][1] = 0x7B90;
                coords[1][2] = 0x124F820;
                coords[1][3] = 0;
                func_00178700(rgba, coords, 0x4007F9059D30BA00ULL, tex_uv, 0x302B4000, 1);
            }

            x += 0x100;
            p++;
        }

        charge = game_work_state.ring_charge;
        if (charge > 0) {
            width = charge * 0x8A / 100;
            rgba[3] = alpha;
            if (charge == 100) {
                phase = game_frame_counter & 0x1F;
                rgba[0] = ((phase < 0x10) ? phase * 2 : (0x20 - phase) * 2) + 0x58;
                phase = game_frame_counter & 0x1F;
                rgba[1] = ((phase < 0x10) ? phase * 2 : (0x20 - phase) * 2) + 0x90;
                phase = game_frame_counter & 0x1F;
                rgba[2] = ((phase < 0x10) ? phase * 2 : (0x20 - phase) * 2) + 0x58;
            } else {
                rgba[0] = (charge << 5) / 100 + 0x30;
                rgba[1] = charge * 0x30 / 100 + 0x40;
                rgba[2] = rgba[1];
            }

            coords[0][0] = 0x7100;
            coords[0][1] = 0x7A90;
            coords[0][2] = 0x124F820;
            coords[0][3] = 0;
            coords[1][0] = (width + 0x710) * 16;
            coords[1][1] = 0x7AD0;
            coords[1][2] = 0x124F820;
            coords[1][3] = 0;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.5f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.6f;
            func_00178700(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        } else if (charge < 0) {
            item_act_h_draw_text_fmt_b(0x90, 0x17, HUD_RING_LABEL);
        }
    }

    RingCharge_Update();
    if ((game_work_state.mode_flags & 0x2000) && game_work_state.regen_frames % 480 == 479) {
        player_add_hp(1);
    }

    if ((game_work_state.mode_flags & 0x4000) && game_work_state.regen_frames % 320 == 319) {
        player_add_mp(1);
    }

    game_work_state.regen_frames++;
    D_0035C33C = game_work_state.cur_hp;
}
