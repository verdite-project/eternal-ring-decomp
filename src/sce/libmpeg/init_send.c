#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>
#include "sdk/eeregs.h"

extern long long D_01B787C0[];

void _sendDataToIPU(int data, int size) {
    long long *tag = (long long *)((((unsigned int)D_01B787C0) & 0x0FFFFFFF) | 0x20000000);
    int p = data;
    int n = size;

    while (n > 0) {
        int len = n > 0xFFF40 ? 0xFFF40 : n;
        int addr = p & 0x0FFFFFFF;
        int id;
        int qwc;

        n -= len;
        id = n != 0 ? 3 : 0;
        qwc = (len + 15) / 16;
        *tag = ((long long)addr << 32) | ((long long)id << 28) | (unsigned int)qwc;
        p += len;
        tag += 2;
    }

    *D4_TADR = (int)D_01B787C0 & 0x0FFFFFFF;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;
}
