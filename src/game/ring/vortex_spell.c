/* The vortex spell's middle states: the ring grows, strikes and shrinks. */
#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"
#include "include_asm.h"

void VortexSpell_Grow(Spell *spell) {
    Vec4 color;

    color = effect_color_128_vec4;
    if (spell->timer < 0x14U) {
        color.vec[0] = color.vec[1] = (f32)(0x14 - spell->timer) * 223.0f / 20.0f + 32.0f;
        color.vec[2] = (f32)(0x14 - spell->timer) * 127.0f / 20.0f + 128.0f;
        func_001A4A68(spell, SPELL_WORK(spell, SpellWorkVortex)->unk_3C,
                SPELL_WORK(spell, SpellWorkVortex)->unk_40, 0.4f);
        SPELL_WORK(spell, SpellWorkVortex)->unk_40 += 2.5f;
        VortexSpell_SpawnSpark(spell);
    } else {
        color.vec[0] = color.vec[1] = 32.0f;
        color.vec[2] = 128.0f;
    }

    ring_cast_h_spawn_orb_a(spell, color.vec);
    if (spell->timer == 1) {
        spell->timer = 0xA1;
        spell->state = 2;
    }
}

void VortexSpell_Strike(Spell *spell) {
    Vec4 orb_color;
    Vec4 color;
    f32 alpha;

    orb_color = D_00355D90;
    color = effect_color_128_vec4;
    ring_cast_h_spawn_orb_a(spell, orb_color.vec);
    ring_spell_snare_release_target(spell);
    func_001A4A68(spell, SPELL_WORK(spell, SpellWorkVortex)->unk_3C,
            SPELL_WORK(spell, SpellWorkVortex)->unk_40, 0.4f);
    VortexSpell_SpawnSpark(spell);
    if (spell->timer == 0x91) {
        ring_cast_h_spawn_rings_a(spell);
        sound_ops_a_play_se_3d(0x215, 0x37007F, spell->pos, 2560.0f);
    }

    if (spell->timer - 0x91 < 3U) {
        func_001A4270(spell);
    }

    if (spell->timer == 0x91) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        Spell_CheckHits(spell, 4, 3.0f);
    }

    if (spell->timer == 0xA0) {
        sound_ops_a_play_se_3d(0x212, 0x48005C, spell->pos, 2560.0f);
    } else if (spell->timer == 0x5A) {
        sound_ops_a_play_se_3d(0x211, 0x480058, spell->pos, 2560.0f);
    }

    if (spell->timer < 0x21U) {
        alpha = (f32)(0x20 - spell->timer) * 0.03125f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    if (spell->timer == 1) {
        spell->timer = 0x80;
        spell->state = 3;
    }
}

void VortexSpell_Shrink(Spell *spell) {
    Vec4 orb_color;
    Vec4 color;
    f32 alpha;

    orb_color = D_00355D90;
    color = effect_color_128_vec4;
    if (spell->timer < 0x40U) {
        orb_color.vec[0] = orb_color.vec[1] = orb_color.vec[2] = (f32)spell->timer * 4.0f;
    } else {
        orb_color.vec[0] = orb_color.vec[1] = orb_color.vec[2] = 255.0f;
    }

    ring_cast_h_spawn_orb_a(spell, orb_color.vec);
    if (spell->timer >= 0x40U) {
        alpha = (f32)(spell->timer - 0x40) * 0.015625f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
        VortexSpell_SpawnSpark(spell);
    }

    color.vec[0] = color.vec[1] = (f32)spell->timer * 223.0f * 0.0078125f + 32.0f;
    color.vec[2] = (f32)spell->timer * 127.0f * 0.0078125f + 128.0f;
    func_001A4A68(spell, SPELL_WORK(spell, SpellWorkVortex)->unk_3C,
            SPELL_WORK(spell, SpellWorkVortex)->unk_40, 0.4f);
    SPELL_WORK(spell, SpellWorkVortex)->unk_3C -= 32.0f;
    SPELL_WORK(spell, SpellWorkVortex)->unk_40 *= 0.95f;
    VortexSpell_SpawnSpark(spell);
}
