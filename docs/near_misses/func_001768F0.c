/*
 * func_001768F0 (0x1768F0): near 55.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The record type below is the three-word view the function writes.
 */
#include "common.h"
#include "sdk/stdlib.h"
#include "game/math.h"
#include "game/player.h"

typedef struct {
    s32 volume;
    s32 pan;
    s32 bend;
} SeSpatialWords;

s32 func_001768F0(Camera *camera, f32 *pos, f32 range, s32 volume, SeSpatialWords *out_spatial) {
    s32 max_dist;
    s32 dist;
    s32 angle;
    s32 cam_angle;
    s32 diff;
    s32 abs_diff;
    s32 bend;
    s32 pan;
    s32 span;
    s32 result;

    max_dist = range;
    dist = Vec_Distance3D(camera->pos, pos);
    angle = Vec_AngleXZ(camera->pos, pos) * RAD_TO_DEG;
    cam_angle = game_camera.rot[1] * RAD_TO_DEG;
    if (angle < 0) {
        angle += 360;
    }
    if (cam_angle < 0) {
        cam_angle += 360;
    }
    diff = angle - cam_angle;
    if (diff < 0) {
        diff += 360;
    }
    if (diff > 180) {
        diff -= 360;
    }
    abs_diff = abs(diff);
    bend = 0;
    if (abs_diff > 80) {
        bend = (abs_diff - 80) * -12;
    }
    if (diff > 90) {
        diff = 180 - diff;
    }
    if (diff < -90) {
        diff = -180 - diff;
    }
    pan = (90 - diff) * 127 / 180;
    result = volume;
    if (max_dist > 200) {
        if (dist >= max_dist) {
            result = 0;
        } else if (dist >= 200) {
            span = max_dist - 200;
            if (span == 0) {
                span = 1;
            }
            result = volume - volume * (dist - 200) / span;
            if (result < 0) {
                result = 0;
            }
        }
    }
    out_spatial->bend = bend;
    out_spatial->pan = pan;
    out_spatial->volume = result;
    return result;
}
