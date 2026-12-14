/*
 * func_0017A300 (0x17A300): near 294 of 361.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Uses the func_00178700 prototype from
 * func_00178700.headers.diff.
 */
#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

s32 func_0017A300(void) {
    SpriteVertex verts[2];
    s32 color[4];
    f32 tex_uv[4];
    s32 alpha;
    s32 pulse;
    u32 phase;
    s32 fade;
    s32 len;
    s32 i;
    RingSelectBar *bar;

    if (game_work_state.unk_26C == 0 && game_work_state.menu_request == 0 &&
        game_work_state.ring_window_always == 1) {
        ring_select_bar.timer = 0xA0;
    }

    if (ring_select_bar.timer == 0) {
        return 0;
    }

    if (ring_select_bar.timer >= 0xA5) {
        alpha = (0xB4 - ring_select_bar.timer) * 8;
    } else if (ring_select_bar.timer > 0x10) {
        alpha = 0x80;
    } else {
        alpha = ring_select_bar.timer * 8;
    }

    bar = &ring_select_bar;
    if (game_work_state.equipped_rings[bar->slot] != 0) {
        len = strlen(spell_entry_table[game_work_state.equipped_rings[bar->slot]].name);
        item_act_h_draw_text_fmt_d(((0x90 - len * 8) >> 1) + 0x1BC, 0x1C,
            spell_entry_table[game_work_state.equipped_rings[bar->slot]].name, alpha / 16);
    }

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    verts[0].pos_x = 0x8640;
    color[0] = 0x80;
    tex_uv[0] = 0.01f;
    tex_uv[2] = 0.499f;
    tex_uv[3] = 0.999f;
    verts[0].pos_y = 0x7940;
    verts[1].pos_x = 0x87C0;
    verts[1].pos_y = 0x7AC0;
    verts[1].pos_z = 0x124F7F0;
    color[2] = 0x80;
    color[1] = 0x80;
    color[3] = alpha;
    tex_uv[1] = 0.0f;
    verts[0].pos_z = 0x124F7F0;
    verts[0].pad = 0;
    verts[1].pad = 0;
    func_00178700(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    verts[0].pos_y = 0x7940;
    tex_uv[0] = 0.5f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.749f;
    tex_uv[3] = 0.999f;
    verts[0].pos_x = 0x87C0;
    verts[1].pos_x = 0x91C0;
    verts[1].pos_y = 0x7AC0;
    verts[1].pos_z = 0x124F7F0;
    verts[0].pos_z = 0x124F7F0;
    verts[0].pad = 0;
    verts[1].pad = 0;
    func_00178700(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    verts[0].pos_y = 0x7940;
    tex_uv[0] = 0.75f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 1.0f;
    verts[0].pos_x = 0x91C0;
    verts[1].pos_x = 0x9280;
    verts[1].pos_y = 0x7AC0;
    verts[1].pos_z = 0x124F7F0;
    verts[0].pos_z = 0x124F7F0;
    verts[0].pad = 0;
    verts[1].pad = 0;
    func_00178700(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    phase = game_frame_counter & 0x1F;
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.999f;
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.999f;
    if (phase < 0x10) {
        pulse = phase * 6;
    } else {
        pulse = (0x20 - phase) * 6;
    }
    pulse += 0x40;

    for (i = 0; i < 5; i++) {
        if (game_work_state.equipped_rings[i] != 0) {
            color[2] = 0x80;
            color[1] = 0x80;
            color[0] = 0x80;
            fade = (bar->slot == i ? pulse : 0x20) - (0x80 - alpha);
            if (fade < 0) {
                fade = 0;
            }
            color[3] = fade;
            IconImage_Upload(game_work_state.equipped_rings[i], 0);
            Texture_SendTexFlush();
            verts[0].pos_x = (i * 32 + 0x878) * 16;
            verts[0].pos_y = 0x7980;
            verts[1].pos_x = (i * 32 + 0x898) * 16;
            verts[1].pos_y = 0x7A80;
            verts[0].pos_z = 0x124F870;
            verts[0].pad = 0;
            verts[1].pos_z = 0x124F870;
            verts[1].pad = 0;
            func_00178700(color, verts, 0x4007FE8555307B00ULL, tex_uv, 0x306B4000, 1);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }
        }
    }

    if (--bar->timer <= 0) {
        bar->timer = 0;
    }
}
