/* Comparison only. The second drop can use an unset height before its roll. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/stdlib.h"
#include "game/core.h"
#include "game/entity.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"

void func_001BA038(void) {
    f32 delta[4];
    f32 pos[4];
    f32 rot[4];
    s32 invisible;
    ActorCtrl *slot;
    ModelInstance *actor;
    u16 count;
    s32 i;
    s32 reset;
    s32 value;
    s32 strength;
    u16 poison_frames;

    count = stage_control->active_slots;
    slot = active_actor_slots;
    invisible = player_render_work.aura_timers[AURA_INVISIBLE] != 0;
    for (i = 0; i < count; i++) {
        if (!(slot->motion.fields.flags & 0x80) &&
                (slot->actor->info->stage_layer & 1) == game_work_state.active_stage_layer &&
                slot->active && slot->entity_id && !Actor_UpdateCulling(slot)) {
            Actor_Update(slot);
        }

        slot++;
    }

    slot = active_actor_slots;
    for (i = 0; i < count; i++) {
        if (slot->active) {
            actor = slot->actor;
            if (slot->entity_id) {
                if (slot->status_timers[0]) {
                    slot->status_timers[0]--;
                    poison_frames = slot->status_timers[0];
                    if (!(poison_frames & 0x3F)) {
                        slot->hit_damage += 2;
                    }
                }

                if (slot->status_timers[2]) {
                    slot->status_timers[2]--;
                }

                if (slot->status_timers[4]) {
                    slot->status_timers[4]--;
                    if (slot->status_timers[4] == 0) {
                        if (invisible) {
                            if (slot->actor->data->status_resist_mask & 8) {
                                slot->target_pos = game_camera.pos;
                                slot->target_rot = game_camera.rot;
                                Vector_Copy(slot->target_a, game_camera.pos);
                                Vector_Copy(slot->cam_rot, game_camera.rot);
                            } else {
                                slot->target_pos = actor_distant_target;
                                slot->target_rot = game_camera.rot;
                                Vector_Copy(slot->target_a, actor_distant_target);
                                Vector_Copy(slot->cam_rot, game_camera.rot);
                            }
                        } else {
                            slot->target_pos = game_camera.pos;
                            slot->target_rot = game_camera.rot;
                            Vector_Copy(slot->target_a, game_camera.pos);
                            Vector_Copy(slot->cam_rot, game_camera.rot);
                        }
                    }
                }

                if (slot->status_timers[5]) {
                    slot->status_timers[5]--;
                }

                if (slot->status_timers[6]) {
                    slot->status_timers[6]--;
                }

                if (slot->status_timers[7]) {
                    slot->hit_damage = 0;
                    slot->status_timers[7]--;
                }

                if (slot->spell_rank) {
                    slot->spell_rank--;
                }

                if (Actor_UpdateCulling(slot)) {
                    goto next;
                }

                if (!(ACTOR_STATUS_BITS(slot) & 0xC00000)) {
                    actor->flags &= ~0x10;
                    if (slot->hit_damage) {
                        if (slot->hit_damage >= slot->health) {
                            slot->health = 0;
                            if (slot->player_damage > 0) {
                                player_award_enemy_exp(slot->actor->data);
                            }
                        } else {
                            slot->health -= slot->hit_damage;
                        }

                        actor->flash_timer = 32;
                    }
                }
            }

            if (slot->motion.fields.flags & 0x80) {
                actor->flags |= 0x10;
                actor->flags2 |= 0x40;
                if (actor->death_frames == 0) {
                    value = rand() % 256;
                    if (game_work_state.accessory_flags & ACCESSORY_FORTUNE) {
                        value /= 2;
                    }

                    if (value < actor->info->drop_chance) {
                        Vector_Copy(pos, actor->pos);
                        rot[0] = rot[2] = 0.0f;
                        rot[1] = actor->rot[1];
                        pos[1] -= actor->height * 0.5f;
                        ItemDrop_Spawn(actor->info->drop_model_id, 1, pos, rot);
                    }
                } else if (actor->death_frames == 16) {
                    /* Retail can read an unset height before rolling the second drop. */
                    pos[1] -= actor->height * 0.5f;
                    value = rand() % 256;
                    if (game_work_state.accessory_flags & ACCESSORY_FORTUNE) {
                        value /= 2;
                    }

                    if (value < actor->info->alt_drop_chance) {
                        Vector_Copy(pos, actor->pos);
                        rot[0] = rot[2] = 0.0f;
                        rot[1] = actor->rot[1];
                        pos[1] -= actor->height * 0.5f;
                        ItemDrop_Spawn(actor->info->alt_drop_model_id, 1, pos, rot);
                    }
                }

                actor->death_frames++;
                if (actor->death_frames > 0x80) {
                    actor->death_frames = 0x80;
                    actor->flags = (actor->flags | 4) & ~0x10;
                }
            } else if (actor->flash_timer) {
                actor->flash_timer--;
                if (actor->flash_timer <= 0) {
                    actor->flash_timer = 0;
                }
            }
        }

next:
        slot++;
    }

    slot = active_actor_slots;
    for (i = 0; i < count; i++) {
        ModelInstance *respawn_actor;

        reset = 0;
        if (slot->active) {
            respawn_actor = slot->actor;
            if (slot->motion.fields.flags & 0x80) {
                switch (respawn_actor->info->spawn_mode) {
                case 0:
                    Vector_Subtract(delta, respawn_actor->info->pos, game_camera.pos);
                    if (respawn_actor->range_sq <
                            (delta[0] * delta[0] + delta[2] * delta[2]) * 0.25f) {
                        reset = 1;
                    }

                    break;
                case 2:
                    stage_entity_spawn_flags[current_stage_id][i / 8] |= 1 << (i % 8);
                    break;
                case 3:
                    if (slot->unk_6A) {
                        slot->unk_6A--;
                        reset = 1;
                    }

                    break;
                }
            }

            if (reset) {
                ui_w29_g_reset_actor_and_update_range(slot, respawn_actor);
            }
        }

        slot++;
    }

    game_work_state.pending_damage += game_work_state.fall_damage;
    if (game_work_state.clock_pause_b == 0) {
        if (game_work_state.damage_flash == 0) {
            strength = (s16)game_work_state.pending_damage;
            if (strength != 0) {
                game_work_state.damage_flash = 32;
                if (player_render_work.rumble_timer == 0) {
                    player_render_work.rumble_timer = 32;
                    strength = strength * 4 + 16;
                    /* The square wraps to a word before the signed shift. */
                    strength *= (u32)strength;
                    strength >>= 4;
                    /* The first value over the limit gives a comparison with an immediate. */
                    value = 8192;
                    if (strength >= value + 1) {
                        strength = value;
                    }

                    player_render_work.rumble_power = strength;
                }
            }
        }

        game_work_state.cur_hp -= game_work_state.pending_damage;
    }

    if (game_work_state.cur_hp <= 0) {
        if ((game_work_state.accessory_flags & ACCESSORY_SACRIFICE) && player_render_work.floor_kind == 0) {
            sound_ops_a_play_se_simple(0x21, 0x3C007F);
            game_work_state.cur_hp = game_work_state.max_hp;
            game_work_state.cur_mp = game_work_state.max_mp;
            ring_owned_counts[0x28]--;
            for (i = 5; i < 10; i++) {
                if (game_work_state.equipped_rings[i] == 0x28) {
                    game_work_state.equipped_rings[i] = 0;
                    break;
                }
            }

            game_work_state.fade_mode = 6;
            game_work_state.fade_speed = 32;
            game_work_state.fade_level = 0;
            Ring_UpdateAccessoryFlags();
        } else {
            game_work_state.cur_hp = 0;
            player_render_work.death_frames++;
        }
    }

    if (player_render_work.death_frames != 0) {
        game_work_state.fade_mode = 3;
        if (player_render_work.death_frames == 1) {
            if (player_render_work.floor_kind == 0) {
                sound_ops_a_play_se_simple(0x1E, 0x3C007F);
            } else if (player_render_work.floor_kind == 1) {
                sound_ops_a_play_se_simple(0x20, 0x3C007F);
            } else if (player_render_work.floor_kind == 2) {
                sound_ops_a_play_se_simple(0x1F, 0x3C007F);
            }

            game_work_state.fade_level = 0;
            Sound_FadeOutAndStopAll();
        }
    }
}
