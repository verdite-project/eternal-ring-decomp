/* Actor model flag sync and actor range dispatch helpers. */
#ifndef ER_UI_UI_W29_G_H
#define ER_UI_UI_W29_G_H

#include "common.h"
#include "actor.h"

typedef struct UiW29GActorSlot {
    ModelInstance *actor; /* 0x000 */
    u8 pad_04[0x56]; /* 0x004 */
    u8 flags; /* 0x05A */
    u8 pad_5B[0x81]; /* 0x05B */
    void (*on_in_range)(struct UiW29GActorSlot *slot); /* 0x0DC */
    void (*on_out_of_range)(struct UiW29GActorSlot *slot); /* 0x0E0 */
    u8 pad_E4[0x9C]; /* 0x0E4 */
} UiW29GActorSlot;

extern ModelInstance *stage_model_slots;

extern void entity_act_e_dispatch_actor_action(UiW29GActorSlot *slot);
extern s32 actor_update_range_flag(UiW29GActorSlot *slot);
s32 ui_w29_g_sync_actor_model_flag(UiW29GActorSlot *slot);
void ui_w29_g_reset_actor_and_update_range(UiW29GActorSlot *slot, ModelInstance *actor);
#endif
