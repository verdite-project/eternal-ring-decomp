/* The particle pool's draw passes. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/math.h"
#include "ee_cache.h"
#include "include_asm.h"

void func_0010E690(void) {
    SpriteVertex verts[2];
    sceVu0IVECTOR color;
    Particle *particle;
    ParticleWorkSprite *sprite;
    ModelInstance *model;
    s32 i;
    s32 j;

    GsState_SetFogColor(0, 0, 0);
    D_0035C48C = 0;
    particle = memory_work_buf_primary;
    for (i = 0; i < 0x200; i++) {
        EE_PREFETCH(0, particle + 1);
        if (particle->active != 0) {
            D_0035C48C++;
            D_01ADCD30[D_0035C48C - 1] = particle;
        }

        particle++;
    }

    GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 2);
    model_strip_tex0 = 0;
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (!(particle->flags & 0x10)) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        if (model->render_flags & 1) {
            for (j = 0; j < model->part_count; j++) {
                Bone_TransformChildren(&model->bones[j]);
            }
        }

        if (model->render_flags & 1) {
            for (j = 0; j < model->part_count; j++) {
                Matrix_Multiply(model->bones[j].mat, model->world_mat, model->bones[j].mat);
            }

            Model_DrawProjectedStrips(model, 0);
        } else {
            Model_DrawOpaqueTexturedStrips(model, particle->color);
        }

        if (particle->timer == 0) {
            particle->active = 0;
        }
    }

    CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (particle->flags & 4) {
            continue;
        }

        if (particle->flags & 0x10) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        /* Retail assumes an integer return before testing the particle timer. */
        CALL_UNPROTOTYPED(s32, Model_DrawTexturedStrips, (ModelInstance *, f32 *))(
                model, particle->color);
        if (particle->timer == 0) {
            particle->active = 0;
        }
    }

    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            Vector_ToInt(color, particle->color);
            Vector_ToInt(&verts[0], particle->pos);
            Vector_ToInt(&verts[1], particle->rot);
            Vector_ToInt(color, particle->color);
            sprite = PARTICLE_WORK(particle, ParticleWorkSprite);
            CALL_UNPROTOTYPED(s32, GifPrim_DrawTexturedSpriteContext2,
                    (s32 *, SpriteVertex *, u64, f32 *, u32))(
                    color, verts, sprite->tex0, sprite->tex_uv, 0x312B4000);
            if (particle->timer == 0) {
                particle->active = 0;
            }
        }
    }

    GsState_SetAlpha(2, 0, 0, 1, 0, 2);
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (!(particle->flags & 4)) {
            continue;
        }

        if (particle->flags & 0x10) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        /* Retail assumes an integer return before testing the particle timer. */
        CALL_UNPROTOTYPED(s32, Model_DrawTexturedStrips, (ModelInstance *, f32 *))(
                model, particle->color);
        if (particle->timer == 0) {
            particle->active = 0;
        }
    }
}

void Particle_DrawAll(void) {
    SpriteVertex verts[2];
    sceVu0IVECTOR color;
    Particle *particle;
    ParticleWorkSprite *sprite;
    ModelInstance *model;
    s32 i;
    s32 j;

    D_0035C48C = 0;
    particle = memory_work_buf_primary;
    for (i = 0; i < 0x200; i++) {
        if (particle->active != 0) {
            D_0035C48C++;
            D_01ADCD30[D_0035C48C - 1] = particle;
        }

        particle++;
    }

    GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 2);
    model_strip_tex0 = 0;
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (!(particle->flags & 0x10)) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        if (model->render_flags & 1) {
            for (j = 0; j < model->part_count; j++) {
                Bone_TransformChildren(&model->bones[j]);
            }
        }

        if (model->render_flags & 1) {
            for (j = 0; j < model->part_count; j++) {
                Matrix_Multiply(model->bones[j].mat, model->world_mat, model->bones[j].mat);
            }

            Model_DrawProjectedStrips(model, 0);
        } else {
            Model_DrawOpaqueFoggedStrips(model, particle->color);
        }

        if (particle->timer == 0) {
            particle->active = 0;
        }
    }

    CALL_UNPROTOTYPED(s32, GsState_SetFogColor, (s32, s32, s32))(0, 0, 0);
    CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (particle->flags & 4) {
            continue;
        }

        if (particle->flags & 0x10) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        /* Retail assumes an integer return before testing the particle timer. */
        CALL_UNPROTOTYPED(s32, Model_DrawFoggedStrips, (ModelInstance *, f32 *))(
                model, particle->color);
        if (particle->timer == 0) {
            particle->active = 0;
        }
    }

    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            Vector_ToInt(color, particle->color);
            Vector_ToInt(&verts[0], particle->pos);
            Vector_ToInt(&verts[1], particle->rot);
            sprite = PARTICLE_WORK(particle, ParticleWorkSprite);
            CALL_UNPROTOTYPED(s32, GifPrim_DrawTexturedSpriteContext2,
                    (s32 *, SpriteVertex *, u64, f32 *, u32))(
                    color, verts, sprite->tex0, sprite->tex_uv, 0x312B4000);
            if (particle->timer == 0) {
                particle->active = 0;
            }
        }
    }

    GsState_SetAlpha(2, 0, 0, 1, 0, 2);
    for (i = 0; i < D_0035C48C; i++) {
        particle = D_01ADCD30[i];
        if (particle->flags & 0x20) {
            continue;
        }

        if (!(particle->flags & 4)) {
            continue;
        }

        if (particle->flags & 0x10) {
            continue;
        }

        model = particle->model;
        if (particle->sub_state == 0) {
            if (particle->flags & 8) {
                ModelXform_BuildZyxViewMatrix(model, particle->pos, particle->rot, particle->scale);
            } else {
                ModelXform_BuildXyzViewMatrix(model, particle->pos, particle->rot, particle->scale);
            }
        } else {
            ModelXform_BuildBillboardViewMatrix(
                    model, particle->pos, particle->rot, particle->scale);
        }

        for (j = 0; j < model->part_count; j++) {
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[j], model->bones[j].mat);
        }

        /* Retail assumes an integer return before testing the particle timer. */
        CALL_UNPROTOTYPED(s32, Model_DrawFoggedStrips, (ModelInstance *, f32 *))(
                model, particle->color);
        if (particle->timer == 0) {
            particle->active = 0;
        }
    }
}
