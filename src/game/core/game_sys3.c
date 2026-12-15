#include "common.h"
#include "game/core.h"
#include "sdk/stdio.h"

void *Stage_CheckArrayFile(const char *filename, void *buffer) {
    if (System_GuardCheckStubA(filename, buffer) != 0) {
        printf("%s\n", filename);
        printf("Cannot Read ARRAY File\n");
    }

    return buffer;
}
