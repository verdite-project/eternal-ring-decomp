/*
 * func_00113460 (0x113460): near 10 of 137.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00113460.headers.diff.
 */
s32 func_00113460(ModelInstance *model, u8 slot, f32 amount) {
    AnimTrack *track;
    AnimKeyframe *keyframe;
    Bone *bone;
    s32 settled;
    s32 n;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;

    settled = 0;
    n = model->part_count;
    track = model->anim_bank->tracks[slot];
    bone = model->bones;
    if (n != 0) {
        do {
            if (bone->skip_anim != 0 || (keyframe = track->keyframes) == NULL) {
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
                if (rot_x > -0.001f && rot_x < 0.001f && rot_y > -0.001f && rot_y < 0.001f && rot_z > -0.001f
                        && rot_z < 0.001f && pos_x > -1.0f && pos_x < 1.0f && pos_y > -1.0f && pos_y < 1.0f
                        && pos_z > -1.0f && pos_z < 1.0f) {
                    settled++;
                }
            }
            bone++;
            n--;
            track++;
        } while (n != 0);
        if (settled < model->part_count) {
            return 0;
        }
    }
    tex_ops_a_select_anim_slot((s32)model, slot);
    return 1;
}
