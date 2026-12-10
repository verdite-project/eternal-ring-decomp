#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"

s32 Spell_CheckInView(Spell *spell, f32 *out_dist) {
    f32 target[4];
    f32 pitch;
    f32 yaw;
    f32 pitch_off;
    f32 yaw_off;

    memset(target, 0, sizeof(target));
    target[3] = 1.0f;
    Effect_AimAngles(game_camera.pos, spell->pos, &pitch, &yaw);
    pitch_off = (f32)fabs((f64)(pitch - game_camera.rot[0]));
    pitch_off = (PI < pitch_off) ? TWO_PI - pitch_off : pitch_off;
    yaw_off = (f32)fabs((f64)(yaw - game_camera.rot[1]));
    yaw_off = (PI < yaw_off) ? TWO_PI - yaw_off : yaw_off;
    *out_dist = Vec_Distance3D(game_camera.pos, spell->pos);
    if (PI / 8.0f < pitch_off || PI / 4.0f < yaw_off) {
        return -1;
    }

    return 0;
}
