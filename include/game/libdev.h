#ifndef ER_GAME_LIBDEV_H
#define ER_GAME_LIBDEV_H

#include "common.h"
#include "actor.h"

/* One side of a damage calculation (Damage_CalcAgainstActor, Damage_CalcAgainstPlayer): the
   attack, the stats it reads by index, the guard rate (a bit per status effect it resists) and its status timers. */
typedef struct DamageTarget {
    ActorAttack *attack;
    s16 *resist_table;
    u16 guard_rate;
    u8 pad_0A[2];
    s16 *status_timers;
    s32 unk_10;
} DamageTarget;

/* The result of a damage calculation: the damage and the event flags it raises. */
typedef struct DamageResult {
    s16 damage;
    u16 event_flags;
    u8 pad_04[0x2C];
} DamageResult;

extern DamageTarget spell_damage_attacker_buf;
extern DamageTarget spell_damage_target_buf;
extern DamageResult craft_preview_result;
/* the experience each level needs to reach the next */
extern s32 level_exp_table[];

void libdev_noop(void);
void craft_clear_preview(void);
s32 craft_roll_variant(s32 mode, s32 tier);
void player_add_hp(s32 amount);
s32 Spell_CalcHealPower(s16 *stats, s16 *elem_power);
void player_add_mp(s32 amount);
void Player_InitStats(void);
void Player_UpdateElemPower(void);
void Ring_GetElemBonus(s32 ring_id, s16 *bonus);
void Accessory_GetElemBonus(s32 accessory_id, s16 *bonus);
void Stage_PushOverlayQueue(s32 kind);
void Damage_CalcAgainstActor(void);
void Damage_CalcAgainstPlayer(void);
void Player_GainExp(s32 exp_gain, s32 play_se);
s32 actor_update_range_flag(ActorCtrl *slot);
void Ui_DrawGreyPulse(s32 enabled);
void Actor_ApplyHitDamage(ActorCtrl *ctrl);
s32 Actor_UpdateCulling(ActorCtrl *slot);
void Actor_UpdateRangeCallbacks(void);
void player_award_enemy_exp(ActorData *data);
#endif
