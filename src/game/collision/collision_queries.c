#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "ee_cache.h"
#include "game/math.h"
#include "game/player.h"
#include "game/item.h"
#include "game/effect.h"
#include "game/libdev.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"

const Vec4 collision_up = { { 0.0f, 1.0f, 0.0f, 1.0f } };
const Vec4 collision_down = { { 0.0f, -1.0f, 0.0f, 1.0f } };

static sceVu0FMATRIX prop_collision_scale = {
    { 1.2f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.2f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.2f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};

s32 Actor_TestTaggedBonesHitPlayer(ActorCtrl *ctrl, s32 kind) {
    f32 part_pos[4];
    f32 player_pos[4];
    ModelInstance *actor;
    s16 *tag;
    f32 radius_sq;
    f32 height;
    s32 i;
    s32 j;
    s32 part;
    s32 count;

    actor = ctrl->actor;
    radius_sq = player_render_work.radius * player_render_work.radius;
    player_pos[0] = game_camera.pos[0];
    player_pos[1] = player_render_work.eye_height_offset;
    height = player_render_work.height;
    player_pos[2] = game_camera.pos[2];
    tag = actor->data->sfx_ids;
    COLLISION_RESULT->hit = 0;
    for (i = 0; i < 32; i++, tag++) {
        if ((*tag & 0xE000) >> 13 == kind) {
            part = *tag & 0xFF;
            if (part == 0xFF) {
                return 0;
            }

            count = Model_CountMarkerStrips(actor, part);
            for (j = 0; j < count; j++) {
                Model_FindMarkerPosition(actor, part, part_pos, j);
                core_w45_d_point_cylinder(part_pos, player_pos, radius_sq, height);
                if (COLLISION_RESULT->hit != 0) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

void Collision_CheckWeaponHits(ModelInstance *weapon, s32 mode) {
    f32 tip[4];
    f32 base[4];
    f32 dir[4];
    f32 origin[4];
    ActorAttack attack;
    ActorCtrl *ctrl;
    ModelInstance *actor;
    WeaponTrailAddress cursor;
    u8 *bits;
    f32 length;
    s32 frame;
    s32 row;
    s32 count;
    s32 i;
    s32 shift;
    s16 *powers;
    s32 result;
    s32 prev_row;
    PlayerRenderWork *work;

    (void)mode;
    frame = weapon->anim_bank->frame_timer;
    /* Direct indexing spills the frame number at the first point copy. */
    cursor.addr = (uptr)weapon_trail_frames + frame * sizeof(WeaponTrailFrame) +
                  player_render_work.model_data->tip_index * sizeof(sceVu0FVECTOR);
    Vector_Copy(tip, cursor.point);
    Vector_Copy(origin, tip);
    cursor.addr = (uptr)weapon_trail_frames + frame * sizeof(WeaponTrailFrame) +
                  (1 - player_render_work.model_data->tip_index) * sizeof(sceVu0FVECTOR);
    Vector_Copy(base, cursor.point);
    /* Retail overwrites the camera vectors before measuring the blade. */
    Vector_Subtract(dir, game_camera.pos, tip);
    Vector_Subtract(dir, game_camera.pos, base);
    Vector_Subtract(dir, base, tip);
    length = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]) * 1.4f;
    sceVu0Normalize(dir, dir);
    count = stage_control->active_slots;
    ctrl = active_actor_slots;
    for (i = 0; i < count; i++, ctrl++) {
        /* The row and previous row are only prepared when there are active slots. */
        row = frame * sizeof(WeaponTrailFrame);
        prev_row = row - sizeof(WeaponTrailFrame);
        result = WEAPON_HIT_DAMAGE;
        if (ctrl->entity_id == 0) {
            continue;
        }

        if (ctrl->health <= 0) {
            continue;
        }

        actor = ctrl->actor;
        if (actor->flags & 1) {
            continue;
        }

        if (actor->flags & 2) {
            continue;
        }

        if (actor->flags & 0x20) {
            continue;
        }

        if (actor->flags & 4) {
            continue;
        }

        if ((actor->info->stage_layer & 1) != game_work_state.active_stage_layer) {
            continue;
        }

        work = &player_render_work;
        bits = &player_render_work.swing_hit_bits[i / 8];
        shift = i % 8;
        if ((*bits >> shift) & 1) {
            continue;
        }

        COLLISION_RESULT->hit = 0;
        Collision_TestSegmentCylinder(
                actor->pos, origin, dir, actor->radius, actor->height, length);
        if (COLLISION_RESULT->hit == 0) {
            continue;
        }

        length = COLLISION_DISTANCE;
        *bits |= 1 << shift;
        if (ctrl->on_weapon_hit != NULL) {
            cursor.addr = (uptr)weapon_trail_frames + row +
                          (1 - work->model_data->tip_index) * sizeof(sceVu0FVECTOR);
            Vector_Copy(SWING_GUARD_HIT->hit_pos, cursor.point);
            cursor.addr = (uptr)weapon_trail_frames + prev_row +
                          (1 - work->model_data->tip_index) * sizeof(sceVu0FVECTOR);
            Vector_Copy(SWING_GUARD_HIT->previous_pos, cursor.point);
            SWING_GUARD_HIT->weapon_flags = work->model_data->flags;
            result = ctrl->on_weapon_hit(ctrl, SWING_GUARD_HIT);
            if (result == WEAPON_HIT_IGNORE) {
                continue;
            }
        }

        if (result != WEAPON_HIT_NO_DAMAGE) {
            if (game_work_state.accessory_flags & ACCESSORY_BURN_EDGE) {
                attack = player_render_work.model_data->attack;
                attack.elements.power[0] += attack.elements.power[6] / 2;
            } else {
                attack = player_render_work.model_data->attack;
            }

            powers = game_work_state.elem_power;
            ctrl->unk_60 |= 1;
            ctrl->unk_62 |= player_render_work.model_data->flags;
            spell_damage_attacker_buf.attack = &attack;
            spell_damage_attacker_buf.status_timers = game_work_state.status_timers;
            spell_damage_target_buf.status_timers = ctrl->status_timers;
            spell_damage_attacker_buf.resist_table = powers;
            spell_damage_target_buf.attack = ctrl->actor->data->attacks;
            spell_damage_target_buf.resist_table = ctrl->actor->data->stats;
            spell_damage_target_buf.status_resist_mask = ctrl->actor->data->status_resist_mask;
            Damage_CalcAgainstActor();
            ctrl->hit_damage += craft_preview_result.damage;
            ctrl->player_damage += craft_preview_result.damage;
            if (game_work_state.accessory_flags & ACCESSORY_BURN_EDGE) {
                if (ctrl->entity_id == 5) {
                    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]++;
                }
            }
        }

        if (ctrl->status_timers[7] == 0 && ctrl->entity_id != 5) {
            effect_w29_b_spawn_spell(2, COLLISION_RESULT->point, COLLISION_RESULT->point,
                    &game_work_state.player_attack, 0x100);
        }
    }
}

s32 Collision_FindStageFloor(f32 *pos, f32 *out_y) {
    ModelInstance *model;
    ModelHmdHeader *hmd;
    ModelHmdCursor strip;
    ModelHmdCursor cursor;
    sceVu0FVECTOR *src;
    f32 floor;
    s32 kind;
    s32 side;
    s32 count;
    s32 i;
    s32 n;
    s32 groups;
    ModelHmdGroup *first_group;
    s32 tri;
    s32 end;
    /* Retail leaves one vector of stack space unused. */
    f32 unused[4];

    (void)unused;
    end = -1;
    side = game_work_state.active_stage_layer;
    kind = end;
    floor = 65536.0f;
    count = stage_control->slot_count;
    model = stage_model_slots;
    for (i = 0; i < count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }

        if (model->flags & 0x20) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, pos, hmd->radius) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        cursor.vert = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        do {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(
                    cursor.vert, cursor.vert + 1, cursor.vert + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            cursor.vert += 3;
        } while (n != 0);

        groups = hmd->group_count;
        first_group = hmd->groups;
        n = hmd->vert_count % 3;
        n--;
        /* A local bound keeps the entry test on the decremented count. */
        if (n != end) {
            do {
                VU0_APPLY_LOADED_MATRIX(cursor.vert, src);
                src++;
                cursor.vert++;
                n--;
            } while (n != -1);
        }

        strip.group = first_group;
        n = groups;
        do {
            cursor.entry = strip.group->entries;
            tri = strip.group->entry_count - 2;
            if (cursor.entry->color[1] == 0xFF) {
                if (cursor.entry->color[2] != 1) {
                    do {
                        core_w45_d_drop_onto_triangle(cursor.entry[0].target,
                                cursor.entry[1].target, cursor.entry[2].target, pos);
                        if (COLLISION_HIT != 0 && COLLISION_POINT(1) < floor) {
                            floor = COLLISION_POINT(1);
                            kind = cursor.entry->color[2];
                        }

                        tri--;
                        cursor.entry++;
                    } while (tri != 0);
                } else {
                    cursor.entry += tri;
                }
            } else {
                cursor.entry += tri;
            }

            strip.entry = cursor.entry + 2;
            n--;
        } while (n != 0);
    }

    *out_y = floor;

    return kind + 1;
}

void func_00121720(void) {
    sceVu0FVECTOR pos;
    sceVu0FVECTOR push;
    Vec4 up = collision_up;
    ModelInstance *model;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    ActorData *data;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 eye_offset;
    f32 eye;
    f32 floor;
    f32 drop_y;
    f32 range;
    s32 groups;
    s32 landed;
    s32 actor_count;
    s32 slot_count;
    s32 prop_count;
    s32 n;
    s32 i;
    s32 count;
    s32 side;
    u8 kind;

    (void)up;
    kind = 0;
    landed = 0;
    floor = 65536.0f;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    eye_offset = player_render_work.eye_height_offset;
    actor_count = stage_control->active_slots;
    side = game_work_state.active_stage_layer;
    model = stage_actor_model_slots;
    radius = player_render_work.radius;
    eye = game_camera.pos[1] + player_render_work.height;
    pos[0] = game_camera.pos[0];
    pos[1] = eye_offset;
    pos[2] = game_camera.pos[2];
    for (i = 0; i < actor_count; i++, model++) {
        data = model->data;
        if (model->flags & 4) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        if (!(data->unk_08 & 4)) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        pos[1] = eye;
        COLLISION_RESULT->hit = 0;
        core_w45_d_cylinder_cylinder(
                pos, radius, player_render_work.height, model->pos, model->radius, model->height);
        if (COLLISION_HIT == 0) {
            continue;
        }

        push[0] = pos[0] - COLLISION_RESULT->point[0];
        push[1] = 0.0f;
        push[2] = pos[2] - COLLISION_RESULT->point[2];
        sceVu0Normalize(push, push);
        Vector_Scale(push, push, radius);
        pos[0] = COLLISION_RESULT->point[0] + push[0];
        pos[2] = COLLISION_POINT(2) + push[2];
    }

    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, game_camera.pos, range) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        }

        n = hmd->vert_count % 3;
        p.group = hmd->groups;
        groups = hmd->group_count;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 1);
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        n = groups;
        do {
            entry = p.group->entries;
            count = p.group->entry_count - 2;
            if (entry->color[0] == 0xFF) {
                do {
                    pos[1] = eye;
                    Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                            entry[2].target, pos, radius, player_render_work.height);
                    if (COLLISION_RESULT->hit != 0) {
                        push[0] = pos[0] - COLLISION_RESULT->point[0];
                        push[1] = 0.0f;
                        push[2] = pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, radius);
                        pos[0] = COLLISION_RESULT->point[0] + push[0];
                        pos[2] = COLLISION_RESULT->point[2] + push[2];
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else if (entry->color[1] == 0xFF) {
                drop_y = eye - 80.0f;
                do {
                    pos[1] = drop_y;
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2];
                        player_render_work.stage_floor_index = i;
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += count;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    model = stage_prop_model_slots;
    for (i = 0; i < prop_count; i++, model++) {
        if (model->flags & 1) {
            continue;
        }

        if (model->flags & 2) {
            continue;
        }

        if ((model->info->stage_layer & 1) != side) {
            continue;
        }

        hmd = model->hmd_data;
        range = hmd->radius + radius;
        if (hmd->vert_count < 4) {
            continue;
        }

        if (Model_IsBeyondRangeXZ(model, game_camera.pos, range) != 0) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count;
        n /= 3u;
        n--;
        while (n != -1) {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        }

        n = hmd->vert_count % 3;
        p.group = hmd->groups;
        groups = hmd->group_count;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        n = groups;
        do {
            entry = p.group->entries;
            count = p.group->entry_count - 2;
            if (entry->color[0] == 0xFF) {
                do {
                    EE_PREFETCH(0, entry + 1);
                    pos[1] = eye;
                    Collision_TestCylinderTriangle(entry[0].target, entry[1].target,
                            entry[2].target, pos, radius, player_render_work.height);
                    if (COLLISION_RESULT->hit != 0) {
                        push[0] = pos[0] - COLLISION_RESULT->point[0];
                        push[1] = 0.0f;
                        push[2] = pos[2] - COLLISION_RESULT->point[2];
                        sceVu0Normalize(push, push);
                        Vector_Scale(push, push, radius);
                        pos[0] = COLLISION_RESULT->point[0] + push[0];
                        pos[2] = COLLISION_RESULT->point[2] + push[2];
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else if (entry->color[1] == 0xFF) {
                drop_y = eye - 80.0f;
                do {
                    EE_PREFETCH(0, entry + 1);
                    pos[1] = drop_y;
                    core_w45_d_drop_onto_triangle(
                            entry[0].target, entry[1].target, entry[2].target, pos);
                    if (COLLISION_RESULT->hit != 0 && COLLISION_RESULT->point[1] < floor) {
                        floor = COLLISION_RESULT->point[1];
                        kind = entry->color[2];
                        landed = 1;
                    }

                    count--;
                    entry++;
                } while (count != 0);
            } else {
                entry += count;
            }

            p.entry = entry + 2;
            n--;
        } while (n != 0);
    }

    if (landed) {
        if (eye < floor) {
            player_render_work.floor_height = floor;
            player_render_work.climbing = 0;
            player_render_work.climb_frames = 0;
            CALL_UNPROTOTYPED(s32, Player_FallToFloor, (void))();
            if (kind == 1 && -50.0f < player_render_work.eye_height_offset -
                                              player_render_work.floor_height) {
                game_work_state.fall_damage = game_work_state.max_hp;
                player_render_work.floor_kind = kind;
                player_render_work.unk_164 = 0x7FFF;
            }
        } else if (floor < player_render_work.eye_height_offset) {
            player_render_work.floor_height = floor;
            player_render_work.fall_frames = 0;
            player_render_work.falling = 0;
            Player_ClimbToFloor();
        } else {
            player_render_work.climbing = 0;
            player_render_work.falling = 0;
            player_render_work.climb_frames = 0;
            player_render_work.fall_frames = 0;
        }
    }

    game_camera.pos[0] = pos[0];
    game_camera.pos[2] = pos[2];
    game_work_state.cur_area =
            stage_model_slots[player_render_work.stage_floor_index].info->flags.fields.area;
    game_work_state.previous_area = 0xFF;
    Stage_CullModelsByArea(current_stage_id);
}

void Collision_SetActorFloorHeights(void) {
    sceVu0FVECTOR pos;
    /* The two constant vectors follow a reserved vector in the stack frame. */
    sceVu0FVECTOR unused;
    Vec4 down = collision_down;
    Vec4 up = collision_up;
    u8 landed[0x100];
    u8 skip[0x100];
    f32 floor[0x100];
    ModelInstance *model;
    ModelInstance *actor;
    ActorCtrl *ctrl;
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 lowest;
    s32 slot_count;
    s32 actor_count;
    s32 count;
    s32 far;
    s32 i;
    s32 j;
    s32 n;
    s32 tri;

    (void)unused;
    (void)down;
    (void)up;
    count = 0;
    slot_count = stage_control->slot_count;
    actor_count = stage_control->active_slots;
    /* Retail calls the clear routine without a prototype here. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(landed, sizeof(landed) / sizeof(u32));
    ctrl = active_actor_slots;
    for (j = 0; j < actor_count; j++, ctrl++) {
        floor[j] = 65536.0f;
        count++;
        ctrl->unk_78 = 0;
        collision_actor_list[j] = ctrl;
    }

    if (count == 0) {
        return;
    }

    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }

        far = 0;
        radius = hmd->radius;
        for (j = 0; j < count; j++) {
            ctrl = collision_actor_list[j];
            actor = ctrl->actor;
            skip[j] = 0;
            if ((model->info->stage_layer & 1) != (actor->info->stage_layer & 1)) {
                skip[j] = 1;
                far++;
            } else if (Model_IsBeyondRangeXZ(model, actor->pos, actor->radius + radius) != 0) {
                skip[j] = 1;
                far++;
            }
        }

        if (far == count) {
            continue;
        }

        Vu0_LoadMatrix(model->world_mat);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        do {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        } while (n != 0);

        n = hmd->vert_count % 3;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        for (j = 0; j < count; j++) {
            if (skip[j] == 0) {
                ctrl = collision_actor_list[j];
                actor = ctrl->actor;
                lowest = floor[j];
                pos[0] = actor->pos[0];
                pos[1] = actor->pos[1] - 80.0f;
                pos[2] = actor->pos[2];
                p.group = hmd->groups;
                n = hmd->group_count;
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0) {
                                if (COLLISION_POINT(1) < lowest) {
                                    actor->model_index = i;
                                    lowest = COLLISION_POINT(1);
                                }

                                landed[j] = 1;
                            }

                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else {
                        entry += tri;
                    }

                    p.entry = entry + 2;
                    n--;
                } while (n != 0);

                floor[j] = lowest;
            }
        }
    }

    ctrl = active_actor_slots;
    for (j = 0; j < actor_count; j++, ctrl++) {
        actor = ctrl->actor;
        if (landed[j] != 0) {
            ctrl->floor_height = floor[j];
        } else {
            ctrl->floor_height = actor->pos[1];
            actor->model_index = 0xFFFF;
        }
    }
}

void Collision_FindPropFloors(void) {
    sceVu0FVECTOR pos;
    sceVu0FMATRIX matrix;
    u8 landed[0x200];
    u8 skip[0x200];
    f32 floor[0x200];
    ModelInstance *model;
    ModelInstance *prop;
    ModelInstance *props;
    ModelHmdHeader *hmd;
    ModelHmdHeader *prop_hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    sceVu0FVECTOR *src;
    sceVu0FVECTOR *dst;
    f32 radius;
    f32 lowest;
    s32 prop_count;
    s32 i;
    s32 slot_count;
    s32 far;
    s32 j;
    s32 n;
    s32 tri;

    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    Memory_ZeroWords(landed, sizeof(landed) / sizeof(u32));
    for (j = 0; j < prop_count; j++) {
        floor[j] = 65536.0f;
    }

    model = stage_model_slots;
    for (i = 0; i < slot_count; i++, model++) {
        if (model->flags & 2) {
            continue;
        }

        hmd = model->hmd_data;
        if (hmd->vert_count < 4) {
            continue;
        }

        far = 0;
        radius = hmd->radius;
        prop = stage_prop_model_slots;
        for (j = 0; j < prop_count; j++, prop++) {
            skip[j] = 0;
            if ((model->info->stage_layer & 1) != (prop->info->stage_layer & 1)) {
                skip[j] = 1;
                far++;
            } else {
                prop_hmd = prop->hmd_data;
                if (Model_IsBeyondRangeXZ(model, prop->pos, prop_hmd->radius + radius) != 0) {
                    skip[j] = 1;
                    far++;
                }
            }
        }

        if (far == prop_count) {
            continue;
        }

        Matrix_Multiply(matrix, model->world_mat, prop_collision_scale);
        Vu0_LoadMatrix(matrix);
        dst = COLLISION_VERTS;
        src = hmd->verts;
        n = hmd->vert_count / 3;
        do {
            EE_PREFETCH(0, src + 3);
            VU0_APPLY_LOADED_MATRIX3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
            src += 3;
            n--;
            dst += 3;
        } while (n != 0);

        n = hmd->vert_count % 3;
        props = stage_prop_model_slots;
        n--;
        while (n != -1) {
            VU0_APPLY_LOADED_MATRIX(dst, src);
            src++;
            dst++;
            n--;
        }

        prop = props;
        for (j = 0; j < prop_count; j++, prop++) {
            if (skip[j] == 0) {
                lowest = floor[j];
                pos[0] = prop->pos[0];
                pos[1] = prop->pos[1] - 80.0f;
                pos[2] = prop->pos[2];
                p.group = hmd->groups;
                n = hmd->group_count;
                do {
                    entry = p.group->entries;
                    tri = p.group->entry_count - 2;
                    if (entry->color[1] == 0xFF) {
                        do {
                            core_w45_d_drop_onto_triangle(
                                    entry[0].target, entry[1].target, entry[2].target, pos);
                            if (COLLISION_HIT != 0) {
                                if (COLLISION_POINT(1) < lowest) {
                                    lowest = COLLISION_POINT(1);
                                    prop->model_index = i;
                                }

                                landed[j] = 1;
                            }

                            tri--;
                            entry++;
                        } while (tri != 0);
                    } else {
                        entry += tri;
                    }

                    p.entry = entry + 2;
                    n--;
                } while (n != 0);

                floor[j] = lowest;
            }
        }
    }
}
