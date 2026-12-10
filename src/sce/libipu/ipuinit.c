/* libipu.a: sceIpuInit (0x001E2578..0x001E2788). */
#include "sdk/eeregs.h"
#include <libipu.h>

typedef unsigned int u128_ipu __attribute__((mode(TI)));

extern union {
    unsigned char b[80];
    volatile u128_ipu q[5];
} D_00351F20;

extern union {
    unsigned short c[16];
    u128_ipu q[2];
} D_00351F70;

void sceIpuInit(void) {
    *D4_CHCR = 1;
    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {
    }

    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[0];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[1];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[2];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[3];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[4];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F20.q[4];
    *IPU_CMD = 0x50000000;
    while (*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0x58000000;
    while (*IPU_CTRL < 0) {
    }

    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F70.q[0];
    *(volatile u128_ipu *)IPU_in_FIFO = D_00351F70.q[1];
    *IPU_CMD = 0x60000000;
    while (*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0x90000000;
    while (*IPU_CTRL < 0) {
    }

    *IPU_CTRL = 0x40000000;
    while (*IPU_CTRL < 0) {
    }

    *IPU_CMD = 0;
    while (*IPU_CTRL < 0) {
    }
}
