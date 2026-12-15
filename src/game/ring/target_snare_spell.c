/* The target snare spell's first two states. */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void TargetSnareSpell_Grow(Spell *spell) {
    f32 scale_a;
    f32 scale_b;

    if (spell->timer >= 0x3CU) {
        scale_a = (f32)(0xB4 - spell->timer) / 120.0f;
        scale_b = (f32)(0xB4 - spell->timer) / 120.0f;
    } else {
        scale_b = 1.0f;
        scale_a = 1.0f;
    }

    func_001A75D0(spell, scale_a, scale_b);
    TargetSnareSpell_SpawnSpinRing(spell, scale_a, scale_b);
    func_001A7130(spell, (f32)(0xB4 - spell->timer) / 180.0f);
    if (spell->timer == 1) {
        func_001A7BD0(spell);
        ring_cast_k_hide_target(spell);
        ring_cast_k_release_target(spell);
        spell->state = 1;
        spell->timer = 0x5B;
    }
}

void TargetSnareSpell_Strike(Spell *spell) {
    f32 color[4];
    f32 scale;
    f32 alpha;
    s32 hit;

    scale = 1.0f;
    if (spell->timer >= 0x26U) {
        if (spell->timer - 0x26 < 0x20U) {
            scale = (f32)(spell->timer - 0x26) * 0.03125f;
        }

        func_001A75D0(spell, 1.0f, scale);
        TargetSnareSpell_SpawnSpinRing(spell, 1.0f, 1.0f);
    } else {
        TargetSnareSpell_SpawnSpinRing(spell, 1.0f, (f32)spell->timer / 38.0f);
    }

    func_001A7130(spell, 1.0f);
    ring_cast_k_release_target(spell);
    TargetSnareSpell_SpawnSpark(spell);
    if (spell->timer - 0x42 < 5U) {
        func_001A81B0(spell);
    }

    if (spell->timer == 0x46) {
        TargetSnareSpell_SpawnRings(spell);
        func_001A7FD0(spell);
        sound_ops_a_play_se_3d(0x216, 0x3C006C, spell->pos, 2560.0f);
    }

    if (spell->timer - 0x30 < 0x11U) {
        alpha = (f32)(0x40 - spell->timer) * 0.0625f;
        color[0] = color[1] = color[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color, alpha);
    } else if (spell->timer < 0x30U) {
        color[0] = color[1] = color[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color, 1.0f);
    }

    if (spell->timer == 0x46) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit = Spell_CheckHits(spell, 4, 3.0f);
        if (hit != 0 && (hit & 0x201)) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x5A) {
        sound_ops_a_play_se_3d(0x212, 0x30007F, spell->pos, 2560.0f);
    }

    if (spell->timer == 1) {
        spell->timer = 0x41;
        spell->state = 2;
    }
}
