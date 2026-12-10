#include "common.h"
#include "game/script.h"
#include "game/enemy.h"
#include "particle.h"

void ScriptOp_SpawnParticle(ScriptCmd *cmd) {
    f32 pos[4];
    f32 vel[4];
    f32 scale[4];
    f32 color[4];

    pos[0] = cmd->args[2].value.as_f32;
    pos[1] = cmd->args[3].value.as_f32;
    pos[2] = cmd->args[4].value.as_f32;
    pos[3] = 1.0f;
    vel[0] = cmd->args[5].value.as_f32;
    vel[1] = cmd->args[6].value.as_f32;
    vel[2] = cmd->args[7].value.as_f32;
    vel[3] = 1.0f;
    scale[0] = cmd->args[8].value.as_f32;
    scale[1] = cmd->args[9].value.as_f32;
    scale[2] = cmd->args[10].value.as_f32;
    scale[3] = 1.0f;
    color[0] = cmd->args[11].value.as_f32;
    color[1] = cmd->args[12].value.as_f32;
    color[2] = cmd->args[13].value.as_f32;
    color[3] = cmd->args[14].value.as_f32;
    Particle_Spawn(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32, pos, vel, scale, color);
    cmd->opcode = 0;
}

void ScriptOp_SetParticleParams(ScriptCmd *cmd) {
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptCmdFloats *floats = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);

    effect_particle_params.life = ints->args[0].value;
    effect_particle_extra.unk_00 = floats->args[8].value;
    effect_particle_params.fade = ints->args[1].value;
    effect_particle_extra.unk_04 = floats->args[9].value;
    effect_particle_params.unk_08 = ints->args[2].value;
    effect_particle_extra.unk_08 = floats->args[10].value;
    effect_particle_params.unk_0C = ints->args[3].value;
    effect_particle_extra.unk_0C = floats->args[11].value;
    effect_particle_params.unk_10 = ints->args[4].value;
    effect_particle_extra.unk_10 = floats->args[12].value;
    effect_particle_params.unk_14 = ints->args[5].value;
    effect_particle_extra.color[0] = floats->args[13].value;
    effect_particle_params.unk_18 = ints->args[6].value;
    effect_particle_extra.color[1] = floats->args[14].value;
    effect_particle_params.ctrl = ints->args[7].value;
    effect_particle_extra.color[2] = floats->args[15].value;
    cmd->opcode = 0;
}
