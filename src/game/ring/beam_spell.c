#include "common.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "sdk/string.h"

void func_0018B010(Spell *spell) {
    f32 origin[4];
    Vec4 scale;
    Vec4 color;
    ActorCtrl *target;
    ActorCtrl *owner;

    memset(origin, 0, sizeof(origin));
    origin[3] = 1.0f;
    target = spell->target;
    switch ((spell->flags & 0x300) >> 8) {
    case 1:
        if (target == NULL) {
            return;
        }

        Vector_Copy(origin, target->actor->pos);
        effect_particle_extra.unk_00 = Vec_Distance3D(origin, spell->pos);
        effect_particle_extra.unk_04 = origin[0];
        effect_particle_extra.unk_08 = origin[1];
        effect_particle_extra.unk_0C = origin[2];
        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL || (owner->motion.fields.flags & 0x80)) {
            return;
        }

        if (ACTOR_WORK(owner, ActorWorkBeamOrigin)->beam_origin == NULL) {
            return;
        }

        Vector_Copy(origin, ACTOR_WORK(owner, ActorWorkBeamOrigin)->beam_origin);
        effect_particle_extra.unk_00 = Vec_Distance3D(origin, spell->pos);
        effect_particle_extra.unk_04 = origin[0];
        effect_particle_extra.unk_08 = origin[1];
        effect_particle_extra.unk_0C = origin[2];
        break;
    }

    scale = D_00355C70;
    effect_particle_params.life = 1;
    effect_particle_extra.color[1] = 2.25f;
    effect_particle_params.unk_08 = 2;
    PARTICLE_CTRL_BITS(&effect_particle_params)->top = effect_particle_params.ctrl =
            effect_particle_params.fade = 0;
    color = D_00355C80;
    scale.vec[1] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[2] = 2.25f;
    Particle_Spawn(0xB, 0x2B, spell->pos, spell->rot, scale.vec, color.vec);
}
