#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

void RingSelectBar_Show(void) {
    if (ring_select_bar.timer != 0) {
        ring_select_bar.timer = 0xA4;
    } else {
        ring_select_bar.timer = 0xB4;
    }

    if (ring_select_bar.slot != game_work_state.ring_slot) {
        game_work_state.ring_charge = 0;
    }

    ring_select_bar.slot = game_work_state.ring_slot;
}

void RingSelectBar_Hide(void) {
    ring_select_bar.timer = 0;
    ring_select_bar.slot = game_work_state.ring_slot;
}

s32 RingSelectBar_Draw(void) {
    s32 verts[2][4];
    s32 color[4];
    f32 tex_uv[4];
    s32 unused[4]; /* The frame keeps one more vector after the texture coordinates. */
    s32 past_fade_in;
    s32 alpha;
    s32 timer;
    s32 pulse;
    u32 phase;
    s32 difference;
    s32 reduction;
    s32 icon_alpha;
    s32 name_length;
    s32 i;
    s32 remaining;
    RingSelectBar *bar;

    /* Address-taking preserves the branch between the two icon brightness values. */
    (void)&difference;
    /* The address of the reduction keeps the slot address calculation inside the loop. */
    (void)&reduction;
    (void)unused;
    if (game_work_state.ring_menu_open_timer == 0 && game_work_state.menu_request == 0 &&
            game_work_state.ring_window_always == 1) {
        ring_select_bar.timer = 160;
    }

    timer = ring_select_bar.timer;
    past_fade_in = timer < 165;
    if (timer == 0) {
        return 0;
    }

    if (!past_fade_in) {
        alpha = (180 - timer) * 8;
    } else if (timer > 16) {
        alpha = 128;
    } else {
        alpha = timer * 8;
    }

    bar = &ring_select_bar;
    if (game_work_state.equipped_rings[bar->slot] != 0) {
        name_length = strlen(spell_entry_table[game_work_state.equipped_rings[bar->slot]].name);
        difference = 144 - name_length * 8;
        Hud_DrawSmallTextWithAlpha((difference >> 1) + 444, 28,
                spell_entry_table[game_work_state.equipped_rings[bar->slot]].name, alpha / 16);
    }

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    color[2] = 0x80;
    color[1] = 0x80;
    color[0] = 0x80;
    color[3] = alpha;
    tex_uv[0] = 0.01f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.499f;
    tex_uv[3] = 0.999f;
    verts[0][0] = 0x8640;
    verts[0][1] = 0x7940;
    verts[0][2] = 0x124F7F0;
    verts[0][3] = 0;
    verts[1][0] = 0x87C0;
    verts[1][1] = 0x7AC0;
    verts[1][2] = 0x124F7F0;
    verts[1][3] = 0;
    Hud_DrawTexturedSprite(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    tex_uv[0] = 0.5f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.749f;
    tex_uv[3] = 0.999f;
    verts[0][0] = 0x87C0;
    verts[0][1] = 0x7940;
    verts[0][2] = 0x124F7F0;
    verts[0][3] = 0;
    verts[1][0] = 0x91C0;
    verts[1][1] = 0x7AC0;
    verts[1][2] = 0x124F7F0;
    verts[1][3] = 0;
    Hud_DrawTexturedSprite(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    tex_uv[0] = 0.75f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 1.0f;
    verts[0][0] = 0x91C0;
    verts[0][1] = 0x7940;
    verts[0][2] = 0x124F7F0;
    verts[0][3] = 0;
    verts[1][0] = 0x9280;
    verts[1][1] = 0x7AC0;
    verts[1][2] = 0x124F7F0;
    verts[1][3] = 0;
    Hud_DrawTexturedSprite(color, verts, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    /* Retail calls the icon pass without the void prototype in scope. */
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    phase = game_frame_counter & 0x1F;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    pulse = (phase < 16 ? phase * 6 : (32 - phase) * 6) + 64;
    for (i = 0; i < 5; i++) {
        if (game_work_state.equipped_rings[i] != 0) {
            color[2] = 0x80;
            color[1] = 0x80;
            color[0] = 0x80;
            reduction = 128 - alpha;
            if (ring_select_bar.slot == i) {
                difference = pulse - reduction;
            } else {
                difference = 32 - reduction;
            }

            icon_alpha = difference >= 0 ? difference : 0;
            color[3] = icon_alpha;
            IconImage_Upload(game_work_state.equipped_rings[i], 0);
            /* Retail also flushes here without the void prototype. */
            CALL_UNPROTOTYPED(s32, Texture_SendTexFlush, (void))();
            verts[0][0] = (i * 32 + GS_SCREEN_ORIGIN_X + 440) * 16;
            verts[0][1] = 0x7980;
            verts[1][0] = (i * 32 + GS_SCREEN_ORIGIN_X + 472) * 16;
            verts[1][1] = 0x7A80;
            verts[0][2] = 0x124F870;
            verts[0][3] = 0;
            verts[1][2] = 0x124F870;
            verts[1][3] = 0;
            Hud_DrawTexturedSprite(color, verts, 0x4007FE8555307B00ULL, tex_uv, 0x306B4000, 1);
            Menu_WaitForTransferInline();
        }
    }

    remaining = --ring_select_bar.timer;
    if (remaining <= 0) {
        ring_select_bar.timer = 0;
    }

    return remaining;
}
