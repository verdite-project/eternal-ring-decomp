/* Effect no-op callbacks and player-relative positioning (0x00162940 - 0x00162A3C). */
#include "common.h"
#include "effect/effect_fx.h"
#include "game/effect.h"

void effect_fx_noop_a(void) {}

void effect_fx_noop_b(void) {}

void effect_fx_noop_c(void) {}

void effect_fx_noop_d(void) {}

void effect_fx_snap_behind_player(Particle *particle) {
    s32 pitch_idx;
    s32 yaw_idx;

    pitch_idx = (s32)((game_camera.rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((game_camera.rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    particle->pos[0] = game_camera.pos[0] -
                       ((sin_cos_table[pitch_idx] * 96.0f) * sin_cos_table[yaw_idx + 0x400]);
    particle->pos[1] = game_camera.pos[1] - (sin_cos_table[yaw_idx] * 96.0f);
    particle->pos[2] = game_camera.pos[2] - ((sin_cos_table[pitch_idx + 0x400] * 96.0f) *
                                                    sin_cos_table[yaw_idx + 0x400]);
}
