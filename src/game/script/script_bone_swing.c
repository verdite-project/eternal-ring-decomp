#include "common.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/script.h"

/* The script command that swings one bone of an entity (rot[0] down for the first half of
 * args[4] frames, back up for the second) and then restores it. */

void Script_SwingBone(ScriptCmd *cmd) {
    ScriptCmdFloats *fargs = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    ScriptCmdInts *iargs = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptWorkBoneSwing *work = SCRIPT_CMD_WORK(cmd, ScriptWorkBoneSwing);
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    s32 bone = func_00114450((s32)entity, cmd->args[2].value.as_s32);
    f32 delta;

    entity->bones[bone].skip_anim = 1;
    if (work->step == 0) {
        work->saved_rot = entity->bones[bone].rot[0];
    }

    delta = 2.0f * (fargs->args[3].value / iargs->args[4].value);
    if (work->step < iargs->args[4].value / 2) {
        entity->bones[bone].rot[0] -= delta;
    } else {
        entity->bones[bone].rot[0] += delta;
    }

    work->step++;
    if (work->step >= iargs->args[4].value) {
        entity->bones[bone].rot[0] = work->saved_rot;
        entity->bones[bone].skip_anim = 0;
        cmd->opcode = 0;
    }
}
