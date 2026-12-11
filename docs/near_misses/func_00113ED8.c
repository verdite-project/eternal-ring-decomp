/*
 * func_00113ED8 (0x113ED8): near 30 of 190.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00113ED8.headers.diff.
 */
void func_00113ED8(ModelInstance *actor, s32 bone_idx, f32 *out_pos, s32 skip) {
    /* unused; gives the retail frame size */
    sceVu0FMATRIX unused;
    sceVu0FVECTOR *verts;
    ModelStripCursor strip;
    ModelPacketCursor p;
    ModelVertex *vert;
    s32 bone;
    s32 part;
    s32 i;
    s32 strips;
    s32 n;

    (void)unused;
    bone = func_00114450((s32)actor, bone_idx);
    if (actor->render_flags & 1) {
        part = actor->anim_bank->tracks[actor->anim_bank->active_slot][bone].part_index;
        if (part == 0xFFFF) {
            return;
        }
    } else {
        part = bone;
    }

    if (actor->render_flags & 0x8000) {
        goto walk_packet;
    }

    verts = actor->part_defs[part].verts;
    strip.head = actor->part_defs[part].strips;
    strips = actor->part_defs[part].strip_count;
    do {
        n = strip.head->tri_count;
        strip.head++;
        do {
            if (254.9f < strip.vert->color[0] && strip.vert->color[1] < 0.1f
                    && strip.vert->color[2] < 0.1f) {
                break;
            }

            n--;
            strip.vert++;
        } while (n != 0);

        if (n != 0) {
            if (skip == 0) {
                goto found_strip_vert;
            }

            skip--;
            strip.vert += n;
        }

        strips--;
    } while (strips != 0);

    return;

found_strip_vert:
    Vector_ApplyMatrix(out_pos, actor->bones[bone].mat, verts[strip.vert->vert_index]);
    return;

found_packet_vert:
    Vector_Copy(out_pos, vert->pos);
    goto apply;

walk_packet:
    p.byte = actor->omd_packet_end;
    for (i = 0; i < actor->part_count; i++) {
        if (actor->render_flags & 1) {
            part = actor->anim_bank->tracks[actor->anim_bank->active_slot][i].part_index;
            if (part == 0xFFFF) {
                continue;
            }
        } else {
            part = i;
        }

        if (i != bone) {
            p.byte += 0x30;
            strips = actor->omd_slots[part].strip_count;
            do {
                strips--;
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                p.head++;
                p.vert += n;
                p.byte += 0x10;
            } while (strips != 0);
        } else {
            strips = actor->omd_slots[part].strip_count;
            p.byte += 0x30;
            do {
                vert = &p.vert[2];
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                do {
                    if (vert->color[1] < 0.1f && 254.9f < vert->color[0]) {
                        break;
                    }

                    n--;
                    vert++;
                } while (n != 0);

                if (n != 0) {
                    if (skip == 0) {
                        goto found_packet_vert;
                    }

                    skip--;
                    vert += n;
                }

                strips--;
                p.vert = vert;
                p.byte += 0x10;
            } while (strips != 0);
        }
    }

    return;

apply:
    Vector_ApplyMatrix(out_pos, actor->bones[bone].mat, out_pos);
}
