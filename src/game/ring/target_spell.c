#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"

void TargetSpell_SpawnBolts(Spell *spell) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    f32 color[4];
    f32 radius;
    f32 aura;
    f32 cos_pitch;
    s32 pitch;
    s32 yaw;
    Spell *spawned;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    memset(scale, 0, sizeof(scale));
    scale[3] = 1.0f;
    memset(color, 0, sizeof(color));
    color[3] = 128.0f;
    radius = (rand() & 0xFFFF) * (1.0f / 65536.0f) * 750.0f + 1500.0f;
    if (player_w33_d_snap_to_target_center(spell) != 0) {
        spell->timer = 1;

        return;
    }

    if (spell->timer < 90) {
        aura = (f32)spell->timer / 90.0f;
    } else if (spell->timer >= 331) {
        aura = (f32)(390 - spell->timer) / 60.0f;
    } else {
        aura = 1.0f;
    }

    player_w33_d_emit_target_aura(spell, aura);
    if (spell->timer % 10 == 0 && spell->timer >= 91 && spell->timer < 331) {
        rot[0] = PI / 2 - (rand() & 0xFFFF) * (1.0f / 65536.0f) * PI;
        rot[1] = PI - (rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
        pitch = (s32)(rot[0] * 4096.0f / TWO_PI) & 0xFFF;
        rot[0] = -rot[0];
        rot[2] = 0.0f;
        yaw = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;
        rot[1] += PI;
        cos_pitch = radius * sin_cos_table[pitch + 0x400];
        pos[0] = spell->pos[0] - cos_pitch * sin_cos_table[yaw];
        pos[1] = spell->pos[1] - radius * sin_cos_table[pitch];
        pos[2] = spell->pos[2] - cos_pitch * sin_cos_table[yaw + 0x400];
        rot[1] -= (rot[1] > PI) ? TWO_PI : ((rot[1] < -PI) ? -TWO_PI : 0.0f);
        spawned = effect_w29_b_spawn_spell(0x47, pos, rot, spell->attack, spell->flags);
        spawned->meta = spell->meta;
    }
}
