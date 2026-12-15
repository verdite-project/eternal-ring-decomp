#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/math.h"

void ModelAnim_BlendHermite(
        f32 *dst, f32 *start, f32 *end, f32 *out_tangent, f32 *in_tangent, f32 blend_t) {
    f32 weights[4];
    f32 t_sq;
    f32 t_cube;
    f32 t_sq3;

    t_sq = blend_t * blend_t;
    t_cube = t_sq * blend_t;
    t_sq3 = t_sq * 3.0f;
    weights[0] = ((2.0f * t_cube) - t_sq3) + 1.0f;
    weights[1] = (t_cube * -2.0f) + t_sq3;
    weights[2] = (t_cube - (2.0f * t_sq)) + blend_t;
    weights[3] = t_cube - t_sq;
    Vector_WeightedSum4(dst, start, end, out_tangent, in_tangent, weights);
}

void ModelAnim_SelectClip(ModelInstance *model, s32 slot) {
    s32 i;

    model->anim_bank->active_slot = slot;
    model->anim_bank->frame_timer = 0;
    for (i = 0; i < model->part_count; i++) {
        model->bones[i].keyframe_idx = 0;
    }
}

s32 ModelAnim_IsClipFinished(ModelInstance *model) {
    AnimBank *anim = model->anim_bank;

    return anim->frame_timer >= anim->clips[anim->active_slot]->duration;
}

void ModelAnim_StepActiveClip(ModelInstance *model) {
    AnimBank *bank;
    AnimClip *clip;
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 i;
    s32 key;
    s32 n;
    f32 t;

    bank = model->anim_bank;
    clip = bank->clips[bank->active_slot];
    track = bank->tracks[bank->active_slot];
    for (i = 0; i < model->part_count; i++, track++) {
        bone = &model->bones[i];
        if (bone->skip_anim != 0 || track->keyframe_count == 0) {
            continue;
        }

        keyframe = &track->keyframes[bone->keyframe_idx];
        n = track->keyframe_count;
        key = bone->keyframe_idx;
        for (; key < n; key++, keyframe++) {
            if (bank->frame_timer < keyframe->frame_time) {
                break;
            }
        }

        if (key == track->keyframe_count) {
            bone->keyframe_idx = 0;
        } else if (key != 0) {
            keyframe--;
            bone->keyframe_idx = key - 1;
            t = (f32)(bank->frame_timer - keyframe->frame_time) / (f32)keyframe->duration;
            ModelAnim_BlendHermite(bone->rot, keyframe->rot, keyframe[1].rot, keyframe->rot_out_tan,
                    keyframe[1].rot_in_tan, t);
            ModelAnim_BlendHermite(bone->local_pos, keyframe->pos, keyframe[1].pos,
                    keyframe->pos_out_tan, keyframe[1].pos_in_tan, t);
        }
    }

    bank->frame_timer++;
    if (clip->duration < bank->frame_timer) {
        bank->frame_timer = 0;
    }
}

s32 ModelAnim_BlendToClip(ModelInstance *model, u8 slot, f32 amount) {
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 settled;
    u32 remaining;
    /* Retail reads the count again after the last bone update. */
    const volatile u16 *part_count;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;

    settled = 0;
    remaining = model->part_count;
    track = model->anim_bank->tracks[slot];
    /* The unsigned entry test keeps the countdown separate from the settled count. */
    if ((u32)settled < remaining) {
        bone = model->bones;
        do {
            if (bone->skip_anim != 0) {
                settled++;
            } else if ((keyframe = track->keyframes) == NULL) {
                settled++;
            } else {
                bone->rot[0] += (keyframe->rot[0] - bone->rot[0]) * amount;
                rot_x = keyframe->rot[0] - bone->rot[0];
                bone->rot[1] += (keyframe->rot[1] - bone->rot[1]) * amount;
                rot_y = keyframe->rot[1] - bone->rot[1];
                bone->rot[2] += (keyframe->rot[2] - bone->rot[2]) * amount;
                rot_z = keyframe->rot[2] - bone->rot[2];
                bone->rot[3] = keyframe->rot[3];
                bone->local_pos[0] += (keyframe->pos[0] - bone->local_pos[0]) * amount;
                pos_x = keyframe->pos[0] - bone->local_pos[0];
                bone->local_pos[1] += (keyframe->pos[1] - bone->local_pos[1]) * amount;
                pos_y = keyframe->pos[1] - bone->local_pos[1];
                bone->local_pos[2] += (keyframe->pos[2] - bone->local_pos[2]) * amount;
                pos_z = keyframe->pos[2] - bone->local_pos[2];
                bone->local_pos[3] = keyframe->pos[3];
                if (rot_x > -0.001f && rot_x < 0.001f && rot_y > -0.001f && rot_y < 0.001f &&
                        rot_z > -0.001f && rot_z < 0.001f && pos_x > -1.0f && pos_x < 1.0f &&
                        pos_y > -1.0f && pos_y < 1.0f && pos_z > -1.0f && pos_z < 1.0f) {
                    settled++;
                }
            }

            bone++;
            track++;
        } while (--remaining != 0);

        part_count = &model->part_count;
        if (settled < *part_count) {
            return 0;
        }
    }

    ModelAnim_SelectClip(model, slot);

    return 1;
}

s32 ModelAnim_BlendToClipWithRotationLimits(
        ModelInstance *model, u8 slot, f32 amount, f32 step_min, f32 step_max) {
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 settled;
    /* Retail reads the count again after the last bone update. */
    const volatile u16 *part_count;
    s32 i;
    f32 step;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;

    settled = 0;
    track = model->anim_bank->tracks[slot];
    i = 0;
    if (i < model->part_count) {
/* The explicit jump keeps the bone index separate from the track cursor. */
next_bone:
        /* A single pass with an early break preserves the rotation and position temporaries. */
        do {
            bone = &model->bones[i];
            if (bone->skip_anim != 0 || (keyframe = track->keyframes) == NULL) {
                settled++;
                break;
            }

            step = (keyframe->rot[0] - bone->rot[0]) * amount;
            if (step < step_min) {
                step = step_min;
            }

            if (step_max < step) {
                step = step_max;
            }

            bone->rot[0] += step;
            rot_x = keyframe->rot[0] - bone->rot[0];
            step = (keyframe->rot[1] - bone->rot[1]) * amount;
            if (step < step_min) {
                step = step_min;
            }

            if (step_max < step) {
                step = step_max;
            }

            bone->rot[1] += step;
            rot_y = keyframe->rot[1] - bone->rot[1];
            step = (keyframe->rot[2] - bone->rot[2]) * amount;
            if (step < step_min) {
                step = step_min;
            }

            if (step_max < step) {
                step = step_max;
            }

            bone->rot[2] += step;
            rot_z = keyframe->rot[2] - bone->rot[2];
            bone->rot[3] = keyframe->rot[3];
            bone->local_pos[0] += (keyframe->pos[0] - bone->local_pos[0]) * amount;
            pos_x = keyframe->pos[0] - bone->local_pos[0];
            bone->local_pos[1] += (keyframe->pos[1] - bone->local_pos[1]) * amount;
            pos_y = keyframe->pos[1] - bone->local_pos[1];
            bone->local_pos[2] += (keyframe->pos[2] - bone->local_pos[2]) * amount;
            pos_z = keyframe->pos[2] - bone->local_pos[2];
            bone->local_pos[3] = keyframe->pos[3];
            if (rot_x > -0.001f && rot_x < 0.001f && rot_y > -0.001f && rot_y < 0.001f &&
                    rot_z > -0.001f && rot_z < 0.001f && pos_x > -1.0f && pos_x < 1.0f &&
                    pos_y > -1.0f && pos_y < 1.0f && pos_z > -1.0f && pos_z < 1.0f) {
                settled++;
            }
        } while (0);

        i++;
        track++;
        if (i < model->part_count) {
            goto next_bone;
        }

        part_count = &model->part_count;
        if (settled < *part_count) {
            return 0;
        }
    }

    ModelAnim_SelectClip(model, slot);

    return 1;
}

u8 *ModelAnim_CopyPartVerts(u8 *arena, ModelInstance *model) {
    sceVu0FVECTOR *src;
    s32 i;
    s32 j;

    arena += 0x10 - ((u32)arena & 0xF);
    for (i = 0; i < model->part_count; i++) {
        src = model->part_defs[i].verts;
        model->bones[i].verts = arena;
        for (j = 0; j < model->part_defs[i].vert_count; j++) {
            VEC4_COPY(arena, &src[j]);
            arena += 0x10;
        }
    }

    return arena;
}

u8 *Model_CopyDrawPacket(u8 *arena, ModelInstance *model) {
    ModelPacketCursor packet;
    u8 *start;
    s32 mesh;
    s32 strip;
    s32 vertices;
    s32 size;
    uptr offset;

    packet.byte = model->omd_packet_end;
    offset = (uptr)arena & 0xF;
    /* Retail tests the masked offset and advances even on an aligned address. */
    if (offset != sizeof(Uint128)) {
        arena += sizeof(Uint128) - offset;
    }

    model->alt_packet_end = arena;
    mesh = 0;
    start = packet.byte;
    if (model->mesh_count != 0) {
        do {
            packet.byte += 3 * sizeof(Uint128);
            for (strip = 0; strip < model->omd_slots[mesh].strip_count; strip++) {
                vertices = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                packet.head++;
                packet.vert += vertices;
                packet.byte += sizeof(Uint128);
            }

            mesh++;
        } while (mesh < model->mesh_count);
    }

    packet.byte += sizeof(Uint128);
    size = packet.byte - start;
    Memory_CopyWords(model->alt_packet_end, start, size / (s32)sizeof(u32));

    return arena + size;
}

void func_00113AC8(ModelInstance *model, s32 part) {
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    s32 i;

    dst = model->part_defs[part].verts;
    src = model->bones[part].verts;
    for (i = 0; i < model->part_defs[part].vert_count; i++) {
        if (i == 5 || i == 7 || i == 0 || i == 1) {
            (*dst)[1] = (*src)[1] + 32.0f + sinf((f32)(game_frame_counter % 314) * 0.1f) * 32.0f;
        }

        dst++;
        src++;
    }
}

void Model_FindFirstMarkerPosition(ModelInstance *model, s32 part_id, f32 *out_pos) {
    /* The frame reserves space for a matrix. */
    sceVu0FMATRIX unused;
    sceVu0FVECTOR *verts;
    ModelStripCursor strip;
    ModelPacketCursor packet;
    ModelVertex *vert;
    s32 bone;
    s32 part;
    s32 i;
    s32 raw_strips;
    s32 raw_verts;
    s32 packet_strips;
    s32 packet_verts;

    (void)unused;
    bone = Model_FindPartBone(model, part_id);
    if (model->render_flags & 1) {
        part = model->anim_bank->tracks[model->anim_bank->active_slot][bone].part_index;
        if (part == 0xFFFF) {
            return;
        }
    } else {
        part = bone;
    }

    if (model->render_flags & 0x8000) {
        goto walk_packet;
    }

    verts = model->part_defs[part].verts;
    raw_strips = model->part_defs[part].strip_count;
    strip.head = model->part_defs[part].strips;
    do {
        raw_verts = strip.head->tri_count;
        strip.head++;
        do {
            raw_verts--;
            if (254.9f < strip.vert->color[0] && strip.vert->color[1] < 0.1f &&
                    strip.vert->color[2] < 0.1f) {
                goto found_strip_vert;
            }

            strip.vert++;
        } while (raw_verts != 0);

        raw_strips--;
    } while (raw_strips != 0);

    return;
found_strip_vert:
    Vector_ApplyMatrix(out_pos, model->bones[bone].mat, verts[strip.vert->vert_index]);

    return;
found_packet_vert:
    Vector_Copy(out_pos, vert->pos);
    goto transform_position;
walk_packet:
    packet.byte = model->omd_packet_end;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part = i;
        }

        if (i != bone) {
            packet.byte += 3 * sizeof(GifQword);
            packet_strips = model->omd_slots[part].strip_count;
            do {
                packet_strips--;
                packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                packet.head++;
                packet.vert += packet_verts;
                packet.byte += sizeof(GifQword);
            } while (packet_strips != 0);
        } else {
            packet.byte += 3 * sizeof(GifQword);
            packet_strips = model->omd_slots[part].strip_count;
            do {
                packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                packet.head++;
                vert = packet.vert;
                packet_verts--;
                while (packet_verts != -1) {
                    packet_verts--;
                    if (254.9f < vert->color[0]) {
                        goto found_packet_vert;
                    }

                    vert++;
                }

                packet_strips--;
                packet.vert = vert;
                packet.byte += sizeof(GifQword);
            } while (packet_strips != 0);
        }
    }

transform_position:
    Vector_ApplyMatrix(out_pos, model->bones[bone].mat, out_pos);
}

void Model_FindMarkerPosition(ModelInstance *model, s32 part_id, f32 *out_pos, s32 skip) {
    /* The frame reserves space for a matrix. */
    sceVu0FMATRIX unused;
    sceVu0FVECTOR *verts;
    ModelStripCursor strip;
    ModelPacketCursor packet;
    ModelVertex *vert;
    s32 bone;
    s32 part;
    s32 i;
    s32 raw_strips;
    s32 raw_verts;
    s32 packet_strips;
    s32 packet_verts;

    (void)unused;
    bone = Model_FindPartBone(model, part_id);
    if (model->render_flags & 1) {
        part = model->anim_bank->tracks[model->anim_bank->active_slot][bone].part_index;
        if (part == 0xFFFF) {
            return;
        }
    } else {
        part = bone;
    }

    if (model->render_flags & 0x8000) {
        goto walk_packet;
    }

    verts = model->part_defs[part].verts;
    raw_strips = model->part_defs[part].strip_count;
    strip.head = model->part_defs[part].strips;
    do {
        raw_verts = strip.head->tri_count;
        strip.head++;
        do {
            if (254.9f < strip.vert->color[0] && strip.vert->color[1] < 0.1f &&
                    strip.vert->color[2] < 0.1f) {
                break;
            }

            raw_verts--;
            strip.vert++;
        } while (raw_verts != 0);

        if (raw_verts != 0) {
            if (skip == 0) {
                goto found_strip_vert;
            }

            skip--;
            strip.vert += raw_verts;
        }

        raw_strips--;
    } while (raw_strips != 0);

    return;
found_strip_vert:
    Vector_ApplyMatrix(out_pos, model->bones[bone].mat, verts[strip.vert->vert_index]);

    return;
found_packet_vert:
    Vector_Copy(out_pos, vert->pos);
    goto transform_position;
walk_packet:
    packet.byte = model->omd_packet_end;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part = i;
        }

        if (i != bone) {
            packet.byte += 3 * sizeof(GifQword);
            packet_strips = model->omd_slots[part].strip_count;
            do {
                packet_strips--;
                packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                packet.head++;
                packet.vert += packet_verts;
                packet.byte += sizeof(GifQword);
            } while (packet_strips != 0);
        } else {
            packet_strips = model->omd_slots[part].strip_count;
            packet.byte += 3 * sizeof(GifQword);
            do {
                ModelPacketCursor vertices;

                vertices.head = packet.head + 1;
                vert = vertices.vert;
                packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                do {
                    if (vert->color[1] < 0.1f && 254.9f < vert->color[0]) {
                        break;
                    }

                    packet_verts--;
                    vert++;
                } while (packet_verts != 0);

                if (packet_verts != 0) {
                    if (skip == 0) {
                        goto found_packet_vert;
                    }

                    skip--;
                    vert += packet_verts;
                }

                packet_strips--;
                packet.vert = vert;
                packet.byte += sizeof(GifQword);
            } while (packet_strips != 0);
        }
    }

    return;
transform_position:
    Vector_ApplyMatrix(out_pos, model->bones[bone].mat, out_pos);
}

s32 Model_CountMarkerStrips(ModelInstance *model, s32 part_id) {
    /* Retail reserves space for a matrix. */
    sceVu0FMATRIX unused;
    ModelStripCursor strip;
    ModelStripCursor next;
    ModelPacketCursor packet;
    s32 bone;
    s32 part;
    s32 raw_strips;
    s32 packet_strips;
    s32 count;
    s32 result;
    s32 i;
    s32 raw_verts;
    s32 packet_verts;

    (void)unused;
    count = 0;
    bone = Model_FindPartBone(model, part_id);
    if (model->render_flags & 1) {
        part = model->anim_bank->tracks[model->anim_bank->active_slot][bone].part_index;
        /* An unmapped part returns the slot offset in the EE track pointer table. */
        result = model->anim_bank->active_slot * sizeof(u32);
        if (part == 0xFFFF) {
            goto done;
        }
    } else {
        part = bone;
    }

    if (model->render_flags & 0x4000) {
        strip.head = model->part_defs[part].strips;
        raw_strips = model->part_defs[part].strip_count;
        do {
            raw_strips--;
            next.head = strip.head + 1;
            raw_verts = strip.head->tri_count;
            do {
                if (254.9f < next.vert->color[0] && next.vert->color[1] < 0.1f &&
                        next.vert->color[2] < 0.1f) {
                    count++;
                    break;
                }

                raw_verts--;
                next.vert++;
            } while (raw_verts != 0);

            strip.vert = next.vert + raw_verts;
        } while (raw_strips != 0);
    } else {
        packet.byte = model->omd_packet_end;
        for (i = 0; i < model->part_count; i++) {
            if (model->render_flags & 1) {
                if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index ==
                        0xFFFF) {
                    continue;
                }

                part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            } else {
                part = i;
            }

            if (i != bone) {
                packet.byte += 3 * sizeof(GifQword);
                packet_strips = model->omd_slots[part].strip_count;
                do {
                    packet_strips--;
                    packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                    packet.head++;
                    packet.vert += packet_verts;
                    packet.byte += sizeof(GifQword);
                } while (packet_strips != 0);
            } else {
                packet.byte += 3 * sizeof(GifQword);
                packet_strips = model->omd_slots[part].strip_count;
                do {
                    packet_strips--;
                    packet_verts = ((s32)(packet.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                    packet.head++;
                    do {
                        if (packet.vert->color[1] < 0.1f && 254.9f < packet.vert->color[0]) {
                            count++;
                            break;
                        }

                        packet_verts--;
                        packet.vert++;
                    } while (packet_verts != 0);

                    packet.vert += packet_verts;
                    packet.byte += sizeof(GifQword);
                } while (packet_strips != 0);
            }
        }
    }

    result = count;
done:

    return result;
}

s32 Model_FindPartBone(ModelInstance *model, s32 part) {
    s32 i;
    s32 result;

    if (model->render_flags & 1) {
        /* Empty models keep the requested part. An exhausted search returns zero. */
        result = part;
        i = 0;
        if (i < model->part_count) {
            do {
                if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == part) {
                    goto found;
                }

                i++;
                result = i < model->part_count;
            } while (result);
        }

        return result;
    }

    return part;
found:

    return i;
}
