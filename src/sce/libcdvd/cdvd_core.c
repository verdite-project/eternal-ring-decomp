/* libcdvd.a: sceCdPosToInt (0x001D8540..0x001D85A0). */

typedef struct {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} sceCdlLOCCD;

int sceCdPosToInt(sceCdlLOCCD *p) {
    unsigned char min = p->minute;
    unsigned char sec = p->second;
    unsigned char sector = p->sector;

    return ((((min >> 4) * 10 + (min & 0xF)) * 60 + ((sec >> 4) * 10 + (sec & 0xF))) * 75 +
                   ((sector >> 4) * 10 + (sector & 0xF))) -
           150;
}
