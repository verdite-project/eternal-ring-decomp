/* Map sky-barrage spell charge state handler (0x00194E40 - 0x00194F57). */
#include "common.h"
#include "player/player_w37_i.h"
#include "sdk/string.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/math.h"

void player_w37_i_sky_charge(PlayerW37ISpell *spell) {
    f32 work_vec[4];
    Vec4 scale_vec;
    Vec4 aux_color;
    Vec4 base_color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    scale_vec = D_00355DF0;
    aux_color = D_00355DA0;
    base_color = effect_color_128_vec4;
    if (spell->timer == 0x3C) {
        spell->se_slot = Sound_PlaySeLoopAtPoint(
                0x210, 0x6C, 0x3C, spell->pos[0], spell->pos[1] + 5120.0f, spell->pos[2], 2560.0f);
    }

    Vector_Copy(work_vec, spell->pos);
    work_vec[1] = spell->param_a;
    SkySpell_SpawnColumn(work_vec, 0x3C - spell->timer, 1.0f);
    if (spell->timer == 1) {
        spell->timer = 2;
        spell->state = 1;
        spell->done_flag = 1;
    }
}
