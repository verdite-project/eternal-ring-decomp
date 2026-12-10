/* GS register constants and TEX0 bit-field helpers. */
#ifndef ER_GFX_GS_H
#define ER_GFX_GS_H

#include "common.h"
#include "gs_reg.h"

#define GS_PSM_CT32 0x00
#define GS_PSM_CT24 0x01
#define GS_PSM_CT16 0x02
#define GS_PSM_CT16S 0x0A
#define GS_PSM_T8 0x13
#define GS_PSM_T4 0x14
#define GS_PSM_T8H 0x1B
#define GS_PSM_T4HL 0x24
#define GS_PSM_T4HH 0x2C

#define GS_FBW_MASK 0x3F
#define GS_DISPFB_FBP_MASK 0x1FF
#define GS_DISPFB_FBW_SHIFT 9
#define GS_DISPFB_FBW_MASK (GS_FBW_MASK << GS_DISPFB_FBW_SHIFT)

#define GIF_TAG_EOP 0x8000

#define ROUND_UP(value, align) (((value) + ((align) - 1)) / (align) * (align))

#endif
