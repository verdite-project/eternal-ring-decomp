#include "common.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game/ui.h"

/* the item units declare the pool through their own particle records, and they include ui.h */
extern MenuParticle *menu_particle_pool;

void MenuParticle_DrawAll(void) {
    /* the tag is built through a pointer held in a register, the cursor is stored directly */
    SprGifArea *area;
    MenuParticle *particle;
    SpriteVertex *screen;
    GifCursor cursor;
    s32 i;
    s32 count;
    /* a plain word pointer: the packet index is read again after the tag store */
    u32 *tag_word;

    area = SPR_GIF_AREA;
    particle = menu_particle_pool;
    Vu0_LoadMatrix(world_view_matrix);
    area->prim_tag.words[0] = 0x8000;
    area->prim_tag.words[1] = 0x20204000;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    do {
        screen = gfx_work_buffer;
        cursor.qw = gif_packet_bufs[gif_packet_index];
        *cursor.qw++ = area->prim_tag;
        for (i = 0; i < 128; i++, particle++) {
            if (particle->active_id != 0) {
                VU0_PROJECT_TO_SCREEN_COPY(
                        screen, particle->pos, cursor.point_vert, particle->color);
                if (((screen->pos_x | screen->pos_y) & 0xFFFF0000) == 0 && screen->pos_z >= 0 &&
                        screen->pos_z <= 0xFFFFFF) {
                    cursor.point_vert->xyz = *screen;
                    cursor.point_vert++;
                    screen++;
                }

                if (particle->timer == 0) {
                    particle->active_id = 0;
                }
            }
        }

        count = screen - gfx_work_buffer;
        if (count != 0) {
            tag_word = gif_packet_bufs[gif_packet_index]->words;
            *tag_word = count | 0x8000;
            /* retail calls it without a prototype in scope */
            CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))(
                    (u32)gif_packet_bufs[gif_packet_index],
                    cursor.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
            SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
        }
    } while (particle - menu_particle_pool < 0x800);
}
