/* Model part direction angle calculation. */
#include "common.h"
#include "gfx/tex_ops_c.h"
#include "actor.h"

void tex_ops_c_calc_part_angles(ModelInstance *model, s32 part_id, f32 *out_angles) {
    s8 unused_buf[0x40];
    f32 vec_out[4];
    f32 vec_in[4];
    s32 part_offset;
    f32 pitch;

    (void)unused_buf;
    memset(vec_in, 0, sizeof(vec_in));
    vec_in[2] = D_00358CB8;
    part_offset = func_00114450((s32)model, part_id) * 0xA0;
    Vu0_ApplyMatrixNoTranslate(vec_out, (u8 *)model->bones + part_offset, vec_in);
    pitch = atan2f(vec_out[1], sqrtf(vec_out[0] * vec_out[0] + vec_out[2] * vec_out[2]));
    out_angles[0] =
            ((pitch + D_00358CBC) - (f32)(s32)((pitch + D_00358CBC) / D_00358CC0) * D_00358CC0) -
            D_00358CBC;
    Vu0_ApplyMatrixNoTranslate(vec_out, (u8 *)model->bones + part_offset, vec_in);
    out_angles[1] = atan2f(vec_out[0], vec_out[2]);
    out_angles[3] = 1.0f;
    out_angles[2] = 0.0f;
}
