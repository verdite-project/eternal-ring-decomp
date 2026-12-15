#ifndef ER_GAME_SCRIPT_H
#define ER_GAME_SCRIPT_H

#include "common.h"
#include "actor.h"

/* An operand value of a script command: an integer or a float, as the opcode reads it. */
typedef union ScriptValue {
    s32 as_s32;
    f32 as_f32;
    u16 as_u16;
    u8 as_u8;
} ScriptValue;

/* A command operand: its kind word, or a packed variable reference, and its value. */
typedef struct ScriptArg {
    s32 type;
    ScriptValue value;
} ScriptArg;

/* One running command of a script VM: its opcode (the command clears it when it is done), its
   operands and its own progress. */
typedef struct ScriptCmd {
    s32 opcode;
    ScriptArg args[16];
    s32 step;
    s32 state;
    u8 pad_8C[0x18];
} ScriptCmd;

/* The operands of a command read as plain integers or plain floats (SCRIPT_CMD_WORK). Retail
   reads them with these types: through ScriptValue, strict aliasing keeps every operand load
   below the stores before it, which retail schedules across. */
typedef struct ScriptIntArg {
    s32 type;
    s32 value;
} ScriptIntArg;

typedef struct ScriptFloatArg {
    s32 type;
    f32 value;
} ScriptFloatArg;

typedef struct ScriptCmdInts {
    s32 opcode;
    ScriptIntArg args[16];
} ScriptCmdInts;

typedef struct ScriptCmdFloats {
    s32 opcode;
    ScriptFloatArg args[16];
} ScriptCmdFloats;

/* The state of the turn commands (SCRIPT_CMD_WORK). */
typedef struct ScriptWorkTurn {
    u8 pad_00[0x84];
    s32 step;
    s32 timer;
    s32 duration;
    s32 pad_90;
    f32 remaining_yaw;
    f32 step_yaw;
    f32 target_yaw;
} ScriptWorkTurn;

/* The state of the colour fade-back command (SCRIPT_CMD_WORK): the colour it started from. */
typedef struct ScriptWorkFadeColor {
    u8 pad_00[0x84];
    s32 step;
    s32 from_a;
    s32 from_b;
} ScriptWorkFadeColor;

/* The state of the camera path command (SCRIPT_CMD_WORK): frames spent nearly still and the
   camera position of the previous frame. */
typedef struct ScriptWorkCameraPath {
    u8 pad_00[0x84];
    s32 step;
    u8 pad_88[8];
    s32 stuck;
    f32 prev_pos[3];
} ScriptWorkCameraPath;

/* The state of the bone swing command (SCRIPT_CMD_WORK): the bone angle it restores. */
typedef struct ScriptWorkBoneSwing {
    u8 pad_00[0x84];
    s32 step;
    u8 pad_88[0xC];
    f32 saved_rot;
} ScriptWorkBoneSwing;

/* A script code word, read whole or as its two 16-bit halves. */
typedef union ScriptCodeWord {
    u32 word;
    u16 half[2];
    u8 byte[4];
} ScriptCodeWord;

/* The state of the camera aim commands (SCRIPT_CMD_WORK): the frame count, the pitch and yaw
   added per frame and the angles to end on. */
typedef struct ScriptWorkCameraAim {
    u8 pad_00[0x84];
    s32 step;
    s32 timer;
    u8 pad_8C[8];
    f32 step_pitch;
    f32 step_yaw;
    f32 target_pitch;
    f32 target_yaw;
} ScriptWorkCameraAim;

/* The state of the turn-view-to-point command (SCRIPT_CMD_WORK): the frame count since the
   start, the frames spent close to the point, the frames the view did not move, the total
   frames, and the view angles of the previous frame. */
typedef struct ScriptWorkLookAt {
    u8 pad_00[0x84];
    s32 frame;
    s32 near_frames;
    s32 stall_frames;
    s32 total_frames;
    f32 prev_pitch;
    f32 prev_yaw;
} ScriptWorkLookAt;

/* The operands of the prop spin commands (SCRIPT_CMD_WORK): the prop slot, the angle added per
   frame (degrees, turned into radians on the first frame) and the frames left. */
typedef struct ScriptWorkSpinProp {
    u8 pad_00[0x08];
    s32 prop_index;
    u8 pad_0C[4];
    f32 angle_step;
    u8 pad_14[4];
    s32 frames_left;
} ScriptWorkSpinProp;

/* The operands of the entity spin commands (SCRIPT_CMD_WORK): the entity kind and index, the
   angle added per frame and the frames left. */
typedef struct ScriptWorkSpinEntity {
    u8 pad_00[0x08];
    s32 kind;
    u8 pad_0C[4];
    s32 index;
    u8 pad_14[4];
    f32 angle_step;
    u8 pad_1C[4];
    s32 frames_left;
} ScriptWorkSpinEntity;

typedef void (*ScriptOpFn)(ScriptCmd *cmd);

/* One script VM: the script it runs, its code pointer, the entity it acts for, its running
   commands and its local variables. */
typedef struct ScriptVm {
    u16 script_id;
    u8 pad_02[2];
    u32 *code;
    ModelInstance *target;
    ScriptCmd cmds[16];
    u8 local_vars[0x200];
} ScriptVm;

#define SCRIPT_CMD_WORK(cmd, type) ((type *)(cmd))
/* A script variable at a byte address, read or written at the width of its type word. */
#define SCRIPT_VAR(addr, type) (*(type *)(addr))
/* One 16-bit half of a script code word: 0 the low half, 1 the high half. */
#define SCRIPT_CODE_HALF(code, i) (((ScriptCodeWord *)(code))->half[i])
/* One byte of a script code word: 0 the lowest. */
#define SCRIPT_CODE_BYTE(code, i) (((ScriptCodeWord *)(code))->byte[i])

extern s8 D_001FF990[];
extern s8 script_command_overflow[];
extern s8 D_001FF992[];
extern s8 D_001FF993[];
extern s8 D_001FF994[];
extern s8 D_001FF99A[];
extern s8 D_001FF99B[];
/* set and cleared by two script ops; while set the free-fly camera does not turn */
extern s8 D_001FFAA4[];
extern ScriptOpFn D_0034CA10[];
extern void *script_var_tables[];
extern ScriptOpFn D_0034CCA0[];
extern ScriptOpFn D_0034CE30[];
extern ScriptVm *script_vm_current;
extern s32 D_0035C54C;
extern u32 *D_0035C550;
extern u8 D_01B1EEB0[];
extern ScriptVm script_vm_contexts[24];
/* never written: 0.0f, lui-addressed */
extern f32 D_0035C384[];
extern f32 D_0035BAC0;

void Script_InitVms(u32 *code);
void Script_BindModelTables(void);
void ScriptOp_StopAllVms(ScriptCmd *cmd);
s32 script_vm_is_active(s32 slot_idx);
u32 *script_vm_skip_op(u32 *code);
s32 Script_FindFreeCommandSlot(ScriptVm *vm);
s32 func_001BD028(void);
s32 func_001BD0C0(void);
s32 Script_RunVmCommands(ScriptVm *vm);
s32 save_w41_a_update_slots(ScriptVm *script);
s32 save_w41_a_step_vm(ScriptVm *script);
s32 Script_EvalCondition(ScriptVm *script, u32 *code);
u32 *Script_EvalAssignment(ScriptVm *script, u32 *code);
void save_w41_a_read_table_var(ScriptArg *out, u32 packed, s32 offset);
void save_w41_a_read_global_var(ScriptArg *out, u32 packed, s32 offset);
void save_w41_a_read_local_var(ScriptArg *out, ScriptVm *script, u32 packed, s32 offset);
void save_w41_a_write_table_var(ScriptArg *src, u32 packed, s32 offset);
void save_w41_a_write_global_var(ScriptArg *src, u32 packed, s32 offset);
void save_w41_a_write_cur_local_var(ScriptArg *src, u32 packed, s32 offset);
void save_w41_a_write_local_var(ScriptArg *src, ScriptVm *script, u32 packed, s32 offset);
void Script_ReadOperand(ScriptVm *vm, u32 *operand, ScriptArg *out);
u32 *Script_IssueCommand(ScriptVm *script, u32 *code);
void save_w32_j_write_target_s32(ScriptArg *target, s32 value);
void save_w32_j_write_target_f32(ScriptArg *target, f32 value);
ModelInstance *script_get_target_entity(s32 kind, s32 index);
void script_op_nop(ScriptCmd *cmd);
void script_op_wait(ScriptCmd *cmd);
void script_op_run_async_task(ScriptCmd *cmd);
void script_op_reset_state(ScriptCmd *cmd);
s32 Script_StartVm(s32 script_id, ModelInstance *target);
u32 *func_001BDFA0(u32 *code, s32 arg);
void func_001BE218(ScriptCmd *cmd);
void script_behav_hit_return_a(ActorCtrl *ctrl);
void script_behav_burst_run(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_hit_return_b(ActorCtrl *ctrl);
void Guard_ShieldTurn(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_set_handlers_a(ActorCtrl *ctrl);
void script_behav_set_handlers_b(ActorCtrl *ctrl);
void script_behav_set_anchor_range(ActorCtrl *ctrl, f32 *anchor_pos, f32 range_limit);
s32 script_behav_is_within_anchor(ActorCtrl *ctrl);
ActorCtrl *script_behav_find_front_peer(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);
void script_behav_init_action_timer(ActorCtrl *ctrl);
void script_behav_init_guard(ActorCtrl *ctrl);
void script_behav_guard_idle_enter(ActorCtrl *ctrl);
void script_behav_guard_patrol(ActorCtrl *ctrl);
void script_behav_guard_alert(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_attack(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_attack_end(ActorCtrl *ctrl);
void script_behav_guard_turn_wait(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_update(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_on_hit(ActorCtrl *ctrl);
void script_behav_guard_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_reset_anim(ActorCtrl *ctrl);
void script_behav_set_shield_flag(ActorCtrl *ctrl, s32 enabled);
s32 script_behav_is_shield_up(ActorCtrl *ctrl);
Spell *script_behav_drop_shield(ActorCtrl *ctrl, f32 y_offset);
void script_behav_drop_shield_zero(ActorCtrl *ctrl);
void script_behav_boss_idle(ActorCtrl *ctrl);
void script_behav_boss_alert(ActorCtrl *ctrl);
void func_001BF5E8(ScriptCmd *cmd);
void func_001BF638(ScriptCmd *cmd);
void ScriptOp_SetStageLayerAndCamera(ScriptCmd *cmd);
void ScriptOp_ClearAuraTimers(ScriptCmd *cmd);
void ScriptOp_GetCameraDistanceSq(ScriptCmd *cmd);
void ScriptOp_OpenMenu(ScriptCmd *cmd);
void ScriptOp_OpenShop(ScriptCmd *cmd);
void ScriptOp_TurnViewToPoint(ScriptCmd *cmd);
void ScriptOp_AdvanceEntityAnim(ScriptCmd *cmd);
void ScriptOp_ShowItemModel(ScriptCmd *cmd);
void ScriptOp_SpinPropX(ScriptCmd *cmd);
void ScriptOp_SpinPropY(ScriptCmd *cmd);
void ScriptOp_SpinPropZ(ScriptCmd *cmd);
void ScriptOp_SetSavedCameraAnchor(ScriptCmd *cmd);
void ScriptOp_SetLookAtTarget(ScriptCmd *cmd);
void ScriptOp_SpawnParticle(ScriptCmd *cmd);
void ScriptOp_SetParticleParams(ScriptCmd *cmd);
void ScriptOp_SpinEntityX(ScriptCmd *cmd);
void ScriptOp_SpinEntityY(ScriptCmd *cmd);
void ScriptOp_SpinEntityZ(ScriptCmd *cmd);
f32 ScriptCameraAim_GetRemainingSq(ScriptCmd *cmd);
void ScriptOp_MoveEntityBy(ScriptCmd *cmd);
void ScriptOp_WalkEntityToPoint(ScriptCmd *cmd);
void ScriptOp_TurnEntityToCamera(ScriptCmd *cmd);
void ScriptOp_AimCameraAtEntity(ScriptCmd *cmd);
s32 ScriptCameraAim_Start(ScriptCmd *cmd, f32 delta_x, f32 delta_y, f32 delta_z);
void ScriptCameraAim_Step(ScriptCmd *cmd);
void save_ui_a_camera_look_at_pos(ScriptCmd *cmd);
void ScriptOp_RestoreStageColors(ScriptCmd *cmd);
#endif
