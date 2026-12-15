/* The game clock's hour, minute, second and day, and the time-of-day blend of sky colour,
   light direction, light colours, fog and clear colour. */
#include "common.h"
#include "include_asm.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game_work.h"

/* The GS RGBAQ word of a fog colour (alpha 0x80, q 1); the channels go through float. */
#define FOG_CLEAR_RGBAQ(c) \
    ((u64)(f32)(c)[0] | (u64)(f32)(c)[1] << 8 | (u64)(f32)(c)[2] << 16 | 0x80000000 | 0x100000000)

void func_00110C00(s32 hour, s32 minute, s32 second) {
    u32 frames;
    s32 now_hour;
    s32 now_minute;
    s32 now_second;
    s32 now;
    s32 delta;
    s32 target;

    frames = game_clock_state.frames;
    now_second = frames % 60;
    now_minute = frames / 60 % 60;
    now_hour = (frames / 3600 + 12) % 24;
    target = minute * 60 + second + (hour + 12) * 3600;
    now = now_second + now_minute * 60 + (now_hour + 12) * 3600;
    delta = now;
    if (delta < target) {
        delta = target - delta;
    } else {
        delta = 86400 - (delta - target);
    }

    game_clock_state.frames += delta;
}

void TimeOfDay_UpdateLight(void) {
    sceVu0FMATRIX light;
    sceVu0FVECTOR sun;
    sceVu0FVECTOR sun_next;
    sceVu0FVECTOR sky;
    sceVu0FVECTOR sky_prev;
    sceVu0IVECTOR fog;
    u32 frames;
    f32 blend;
    f32 angle;
    f32 scale;

    frames = game_clock_state.frames;
    game_clock_state.second = frames % 60;
    game_clock_state.minute = frames / 60 % 60;
    game_clock_state.hour = (frames / 3600 + 12) % 24;
    game_clock_state.day = (frames + 43200) / 86400;
    if (stage_control->settings.time_of_day_light == 0) {
        return;
    }

    blend = (f32)(frames % 3600) / 3600.0f;
    Vector_Scale(sky, D_0032EAF0[(game_clock_state.hour + 1) % 24], blend);
    Vector_Scale(sky_prev, D_0032EAF0[game_clock_state.hour], 1.0f - blend);
    Vector_Add(sky, sky, sky_prev);
    Vector_MultiplyComponents(entity_color_matrix.m[3], D_001FF2C0[3], sky);
    Vector_MultiplyComponents(entity_color_matrix.m[0], D_001FF2C0[0], sky);
    Vector_MultiplyComponents(entity_color_matrix.m[1], D_001FF2C0[1], sky);
    Vector_MultiplyComponents(entity_color_matrix.m[2], D_001FF2C0[2], sky);
    sun[0] = (f32)game_clock_state.hour / 12.0f * PI;
    sun[1] = sun[2] = 0.0f;
    angle = sun[0] + PI;
    angle -= (f32)(s32)(angle / TWO_PI) * TWO_PI;
    sceVu0RotMatrixZ(light, identity_matrix, angle - PI);
    sun[0] = 0.0f;
    sun[1] = 0.866f;
    sun[2] = 0.5f;
    Vector_ApplyMatrix(sun, light, sun);
    sun_next[0] = (f32)((game_clock_state.hour + 1) % 24) / 12.0f * PI;
    sun_next[1] = sun_next[2] = 0.0f;
    angle = sun_next[0] + PI;
    angle -= (f32)(s32)(angle / TWO_PI) * TWO_PI;
    sceVu0RotMatrixZ(light, identity_matrix, angle - PI);
    sun_next[0] = 0.0f;
    sun_next[1] = 0.866f;
    sun_next[2] = 0.5f;
    Vector_ApplyMatrix(sun_next, light, sun_next);
    Vector_Scale(sun, sun, 1.0f - blend);
    Vector_Scale(sun_next, sun_next, blend);
    Vector_Add(sun, sun, sun_next);
    Vector_Scale(sun, sun, 3.0f);
    scale = 1.0f - (sky[1] + sky[1]);
    Vector_Scale(sun, sun, 1.0f - scale);
    light[0][0] = D_001FF280[0][0] * scale + sun[0];
    light[0][1] = D_001FF280[0][1] * scale + sun[0];
    light[0][2] = D_001FF280[0][2] * scale + sun[0];
    light[1][0] = D_001FF280[1][0] * scale + sun[1];
    light[1][1] = D_001FF280[1][1] * scale + sun[1];
    light[1][2] = D_001FF280[1][2] * scale + sun[1];
    light[2][0] = D_001FF280[2][0] * scale + sun[2];
    light[2][1] = D_001FF280[2][1] * scale + sun[2];
    light[2][2] = D_001FF280[2][2] * scale + sun[2];
    Vector_Copy(light[3], D_001FF280[3]);
    Vector_Scale(light[0], light[0], 0.25f);
    Vector_Scale(light[1], light[1], 0.25f);
    Vector_Scale(light[2], light[2], 0.25f);
    sceVu0CopyMatrix(D_001F5880.m, light);
    stage_control->settings.fog_near = D_001FF318[0] * ((0.5f - sky[0]) * 5.0f + 1.0f);
    fog[0] = sky[0] * stage_fog_color[0];
    fog[1] = sky[1] * stage_fog_color[1];
    fog[2] = sky[2] * stage_fog_color[2];
    Vector_CopyQuadword(&stage_control->settings.fog_red, fog);
    game_dbuff_clear_rgbaq[0] = FOG_CLEAR_RGBAQ(fog);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = FOG_CLEAR_RGBAQ(fog);
    game_dbuff_context2_clear_rgbaq[0] = FOG_CLEAR_RGBAQ(fog);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = FOG_CLEAR_RGBAQ(fog);
}
