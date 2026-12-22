#include "common.h"
#include "sdk/stdlib.h"
#include "game/math.h"
#include "game/player.h"
#include "game/sound.h"

s32 Sound_ComputeSpatialMix(
        Camera *camera, f32 *pos, f32 range, s32 volume, SeSpatialResult *out_spatial) {
    s32 max_distance;
    s32 distance;
    s32 sound_angle;
    s32 camera_angle;
    s32 relative_angle;
    s32 offset_angle;
    s32 angular_distance;
    s32 bend;
    s32 pan;
    s32 span;
    s32 attenuated_volume;

    /* Taking the address keeps the upper wrap as a branch. */
    (void)&offset_angle;
    max_distance = range;
    distance = Vec_Distance3D(camera->pos, pos);
    sound_angle = Vec_AngleXZ(camera->pos, pos) * RAD_TO_DEG;
    camera_angle = game_camera.rot[1] * RAD_TO_DEG;
    if (sound_angle < 0) {
        sound_angle += 360;
    }

    if (camera_angle < 0) {
        camera_angle += 360;
    }

    relative_angle = camera_angle - sound_angle;
    offset_angle = relative_angle < 0 ? relative_angle + 360 : relative_angle;
    if (offset_angle > 180) {
        offset_angle -= 360;
    }

    angular_distance = abs(offset_angle);
    bend = angular_distance > 80 ? (angular_distance - 80) * -12 : 0;
    if (offset_angle > 90) {
        offset_angle = 180 - offset_angle;
    }

    if (offset_angle < -90) {
        offset_angle = -180 - offset_angle;
    }

    pan = (90 - offset_angle) * 127 / 180;
    if (max_distance <= 200) {
        attenuated_volume = volume;
    } else if (distance >= max_distance) {
        attenuated_volume = 0;
    } else if (distance < 200) {
        attenuated_volume = volume;
    } else {
        span = max_distance - 200;
        /* Retail keeps the zero guard even after the short-range check. */
        if (span == 0) {
            span = 1;
        }

        attenuated_volume = volume - volume * (distance - 200) / span;
        if (attenuated_volume < 0) {
            attenuated_volume = 0;
        }
    }

    out_spatial->bend = bend;
    out_spatial->pan = pan;
    out_spatial->volume = attenuated_volume;

    return attenuated_volume;
}
