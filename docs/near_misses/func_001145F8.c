/*
 * func_001145F8 (0x1145F8): near 183 of 414.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001145F8.headers.diff.
 */

/* Marks a screen vertex outside the GS window or depth range so that the GS skips it. */
#define SHADOW_CLIP(v)                                                                    \
    ((v).w[3] = ((u32)(v).w[2] > 0xFFFFFF || ((v).w[0] | (v).w[1]) & 0xFFFF0000) ? (v).w[3] | 0x8000 \
                                                                                 : (v).w[3])

void func_001145F8(ModelInstance *model) {
    GsGifTag unused;
    GsQuadWords color;
    sceVu0FVECTOR *verts;
    GsQuadWords *screen;
    GsQuadWords *buf;
    s32 i;
    s32 part;
    s32 n;
    s32 strips;
    s32 adc;
    s32 qwc;

    unused = D_003541E0;
    (void)unused;
    memset(&color, 0, sizeof(color));
    color.w[3] = 0x80;
    ModelXform_BuildShadowViewMatrix(model);
    for (i = 0; i < model->part_count; i++) {
        ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
    }

    if (model->render_flags & 1) {
        for (i = 0; i < model->part_count; i++) {
            func_00107A60(&model->bones[i]);
        }
    }

    MODEL_SHADOW_SPR->tag.w[2] = 0x41;
    MODEL_SHADOW_SPR->tag.w[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (part == 0xFFFF) {
                continue;
            }
        } else {
            part = i;
        }

        MODEL_SHADOW_SPR->part = &model->part_defs[part];
        Matrix_Multiply(MODEL_SHADOW_SPR->matrix, model->view_mat, model->bones[i].mat);
        Vu0_LoadMatrix(MODEL_SHADOW_SPR);
        verts = MODEL_SHADOW_SPR->part->verts;
        MODEL_SHADOW_SPR->vert_count = MODEL_SHADOW_SPR->part->vert_count;
        screen = D_002CEAC0;
        for (n = MODEL_SHADOW_SPR->vert_count / 3 - 1; n != -1; n--) {
            VU0_PROJECT3_LOAD(verts[0], verts[1], verts[2]);
            VU0_PROJECT3_STORE(&screen[0], &screen[1], &screen[2]);
            SHADOW_CLIP(screen[0]);
            SHADOW_CLIP(screen[1]);
            SHADOW_CLIP(screen[2]);
            verts += 3;
            screen += 3;
        }

        for (n = MODEL_SHADOW_SPR->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(screen, verts);
            SHADOW_CLIP(screen[0]);
            verts++;
            screen++;
        }

        MODEL_SHADOW_SPR->strip.head = MODEL_SHADOW_SPR->part->strips;
        for (strips = MODEL_SHADOW_SPR->part->strip_count - 1; strips != -1; strips--) {
            n = MODEL_SHADOW_SPR->strip.head->tri_count;
            MODEL_SHADOW_SPR->tag.w[0] = n | 0x8000;
            MODEL_SHADOW_SPR->tag.w[1] =
                    ((MODEL_SHADOW_SPR->strip.head->prim & 0x7FF) << 15 | 0x20004000) & 0xFFE7FFFF;
            MODEL_SHADOW_SPR->vert.head = MODEL_SHADOW_SPR->strip.head + 1;
            MODEL_SHADOW_SPR->pkt = D_0035B920[D_0035B898];
            *MODEL_SHADOW_SPR->pkt = MODEL_SHADOW_SPR->tag;
            MODEL_SHADOW_SPR->pkt++;
            adc = 0;
            for (n--; n != -1; n--) {
                adc = (adc << 1) & 7;
                screen = &D_002CEAC0[MODEL_SHADOW_SPR->vert.vert->vert_index];
                MODEL_SHADOW_SPR->pkt[1] = *screen;
                adc |= (screen->w[3] & 0x8000) >> 15;
                MODEL_SHADOW_SPR->pkt[1].w[2] += 0x2000;
                if (adc != 0) {
                    MODEL_SHADOW_SPR->pkt[1].w[3] |= 0x8000;
                }

                MODEL_SHADOW_SPR->pkt[0] = color;
                MODEL_SHADOW_SPR->vert.vert++;
                MODEL_SHADOW_SPR->pkt += 2;
            }

            MODEL_SHADOW_SPR->strip.head = MODEL_SHADOW_SPR->vert.head;
            buf = D_0035B920[D_0035B898];
            qwc = MODEL_SHADOW_SPR->pkt - buf;
            if (qwc != 0) {
                GifDma_SendSprChain((u32)buf, qwc);
                D_0035B898 = D_0035B898 == 0;
                MODEL_SHADOW_SPR->pkt = D_0035B920[D_0035B898];
            }
        }

        buf = D_0035B920[D_0035B898];
        qwc = MODEL_SHADOW_SPR->pkt - buf;
        if (qwc != 0) {
            GifDma_SendSprChain((u32)buf, qwc);
            D_0035B898 = D_0035B898 == 0;
            MODEL_SHADOW_SPR->pkt = D_0035B920[D_0035B898];
        }
    }
}
