/* Model part direction angle calculation. */
#include "common.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/math.h"
#include "sdk/string.h"

void Model_GetPartFacingAngles(ModelInstance *model, s32 part_id, f32 *out_angles) {
    s8 unused_buf[0x40]; /* Retail reserves a matrix in this frame. */
    f32 vec_out[4];
    f32 vec_in[4];
    s32 bone;
    f32 pitch;

    (void)unused_buf;
    memset(vec_in, 0, sizeof(vec_in));
    vec_in[2] = 1000000.0f;
    bone = Model_FindPartBone(model, part_id);
    Vu0_ApplyMatrixNoTranslate(vec_out, model->bones[bone].mat, vec_in);
    pitch = atan2f(vec_out[1], sqrtf(vec_out[0] * vec_out[0] + vec_out[2] * vec_out[2]));
    out_angles[0] = ((pitch + PI) - (f32)(s32)((pitch + PI) / TWO_PI) * TWO_PI) - PI;
    Vu0_ApplyMatrixNoTranslate(vec_out, model->bones[bone].mat, vec_in);
    out_angles[1] = atan2f(vec_out[0], vec_out[2]);
    out_angles[3] = 1.0f;
    out_angles[2] = 0.0f;
}
