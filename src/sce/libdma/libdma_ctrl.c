/* libdma.a: sceDmaPause and sceDmaRestart (0x001D5198..0x001D51D4). */
int sceDmaPause(void *ch) {
    int v = *(int *)ch;

    *(int *)ch = v & ~0x100;

    return ((unsigned int)v >> 8) & 1;
}

int sceDmaRestart(void *ch) {
    int v = *(int *)ch;

    *(int *)ch = v & ~0x100;

    return ((unsigned int)v >> 8) & 1;
}
