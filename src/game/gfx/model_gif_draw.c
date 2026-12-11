#include "common.h"
#include "include_asm.h"
#include "game/math.h"

INCLUDE_ASM(func_00104D48);
INCLUDE_ASM(func_00106230);
INCLUDE_ASM(func_00106A38);

void Bone_TransformChildren(Bone *bone) {
    if (bone->child != NULL) {
        VU0_LOAD_MATRIX(bone->mat);
        bone = bone->child;
        VU0_MATRIX_MULTIPLY_IN_PLACE(bone->mat);
        while (bone->sibling != NULL) {
            bone = bone->sibling;
            VU0_MATRIX_MULTIPLY_IN_PLACE(bone->mat);
        }
    }
}
