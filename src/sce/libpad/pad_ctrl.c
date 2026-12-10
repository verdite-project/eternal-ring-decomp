/* libpad.a: scePadInfoAct..scePadInfoMode (0x001D6A18..0x001D6CF8). */
#include "sdk/libpad.h"

typedef struct {
    unsigned char pad00[0x30];
    unsigned char act[4][4];
    unsigned char comb[4][4];
    unsigned short mode[4];
    int frame;
    unsigned char pad5C[8];
    unsigned char unk64;
    unsigned char unk65;
    unsigned char pad66[2];
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6A;
    unsigned char unk6B;
    unsigned char pad6C[5];
    unsigned char reqState;
    unsigned char unk72;
    unsigned char pad73[0x0D];
} PadDmaArea;

extern PadDmaArea *scePadGetDmaStr(int port, int slot);

int scePadInfoAct(int port, int slot, int act, int term) {
    PadDmaArea *dma;

    dma = scePadGetDmaStr(port, slot);
    if (dma->unk72 != 1 || dma->unk64 < 2) {
        return 0;
    }

    if (act >= dma->unk6A) {
        return 0;
    }

    if (act == -1) {
        return dma->unk6A;
    }

    switch (term) {
    case 1:
        return dma->act[act][0];
    case 2:
        return dma->act[act][1];
    case 3:
        return dma->act[act][2];
    case 4:
        return dma->act[act][3];
    default:
        return 0;
    }
}

int scePadInfoComb(int port, int slot, int comb, int term) {
    PadDmaArea *dma;

    dma = scePadGetDmaStr(port, slot);
    if (dma->unk72 != 1 || dma->unk64 < 2) {
        return 0;
    }

    if (comb == -1) {
        return dma->unk6B;
    }

    if (comb >= dma->unk6B) {
        return 0;
    }

    switch (term) {
    case -1:
        return dma->comb[comb][0];
    case 0:
        return dma->comb[comb][1];
    case 1:
        return dma->comb[comb][2];
    case 2:
        return dma->comb[comb][3];
    default:
        return 0;
    }
}

int scePadInfoMode(int port, int slot, int term, int index) {
    PadDmaArea *dma;

    dma = scePadGetDmaStr(port, slot);
    if (dma->unk72 != 1 || dma->reqState == 2) {
        return 0;
    }

    switch (term) {
    case 1:
        if (dma->unk65 == 0xF3) {
            return 0;
        }

        return dma->unk65 >> 4;
    case 2:
        if (dma->unk64 == 1) {
            return 0;
        }

        return dma->mode[dma->unk69];
    case 3:
        if (dma->unk64 == 1) {
            return 0;
        }

        return dma->unk69;
    case 4:
        if (dma->unk64 == 1) {
            return 0;
        }

        if (index == -1) {
            return dma->unk68;
        }

        if (index < dma->unk68) {
            return dma->mode[index];
        }

        return 0;
    default:
        return 0;
    }
}
