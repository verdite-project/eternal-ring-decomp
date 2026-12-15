/* GS privileged-register numbers and the A+D packets that write them through GIF PATH3. */
#ifndef ER_GS_REG_H
#define ER_GS_REG_H

#include "common.h"

#define GS_REG_PRIM 0x00
#define GS_REG_RGBAQ 0x01
#define GS_REG_UV 0x03
#define GS_REG_XYZ2 0x05
#define GS_REG_TEX0_1 0x06
#define GS_REG_TEX0_2 0x07
#define GS_REG_CLAMP_1 0x08
#define GS_REG_CLAMP_2 0x09
#define GS_REG_TEX1_1 0x14
#define GS_REG_TEX1_2 0x15
#define GS_REG_TEX2_1 0x16
#define GS_REG_TEX2_2 0x17
#define GS_REG_XYOFFSET_1 0x18
#define GS_REG_XYOFFSET_2 0x19
#define GS_REG_PRMODECONT 0x1A
#define GS_REG_PRMODE 0x1B
#define GS_REG_TEXCLUT 0x1C
#define GS_REG_TEXA 0x3B
#define GS_REG_FOGCOL 0x3D
#define GS_REG_TEXFLUSH 0x3F
#define GS_REG_SCISSOR_1 0x40
#define GS_REG_SCISSOR_2 0x41
#define GS_REG_ALPHA_1 0x42
#define GS_REG_ALPHA_2 0x43
#define GS_REG_TEST_1 0x47
#define GS_REG_TEST_2 0x48
#define GS_REG_PABE 0x49
#define GS_REG_FRAME_1 0x4C
#define GS_REG_FRAME_2 0x4D
#define GS_REG_ZBUF_1 0x4E
#define GS_REG_ZBUF_2 0x4F
#define GS_REG_BITBLTBUF 0x50
#define GS_REG_TRXPOS 0x51
#define GS_REG_TRXREG 0x52
#define GS_REG_TRXDIR 0x53

/* One register write of an A+D packet: the data, then the register number. */
typedef struct {
    u64 data;
    u64 reg;
} GsAdPair;

/* A position in an A+D packet: the GIF tag words, then the register writes. */
typedef union {
    u32 *word;
    GsAdPair *pair;
} GsAdCursor;
#endif
