#include "sdk/libmpeg.h"
#include <libmpeg_internal.h>

typedef struct {
    unsigned long long id;
    unsigned long long mask;
} StrDesc;

extern StrDesc scePackStreamDesc[10];

long long _type2id(int type, int ch) {
    long long id = 0;
    int sh = 0;

    if ((unsigned int)type < 10) {
        switch (scePackStreamDesc[type].mask) {
        case 0xFFFFFFFFFFULL:
            sh = 0;
            break;
        case 0xFFFF000000ULL:
            sh = 24;
            break;
        case 0xFF00000000ULL:
            sh = 32;
            break;
        }

        id = scePackStreamDesc[type].id | ((long long)ch << sh);
    }

    return id;
}
