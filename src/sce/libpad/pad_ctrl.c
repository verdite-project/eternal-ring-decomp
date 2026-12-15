#include "sdk/libpad.h"

int scePadInfoAct(int port, int slot, int act, int term) {
    PadDmaArea *dma;

    dma = scePadGetDmaStr(port, slot);
    if (dma->unk_72 != 1 || dma->unk_64 < 2) {
        return 0;
    }

    if (act >= dma->unk_6A) {
        return 0;
    }

    if (act == -1) {
        return dma->unk_6A;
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
    if (dma->unk_72 != 1 || dma->unk_64 < 2) {
        return 0;
    }

    if (comb == -1) {
        return dma->unk_6B;
    }

    if (comb >= dma->unk_6B) {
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
    if (dma->unk_72 != 1 || dma->req_state == 2) {
        return 0;
    }

    switch (term) {
    case 1:
        if (dma->unk_65 == 0xF3) {
            return 0;
        }

        return dma->unk_65 >> 4;
    case 2:
        if (dma->unk_64 == 1) {
            return 0;
        }

        return dma->mode[dma->unk_69];
    case 3:
        if (dma->unk_64 == 1) {
            return 0;
        }

        return dma->unk_69;
    case 4:
        if (dma->unk_64 == 1) {
            return 0;
        }

        if (index == -1) {
            return dma->unk_68;
        }

        if (index < dma->unk_68) {
            return dma->mode[index];
        }

        return 0;
    default:
        return 0;
    }
}
