#include "sdk/libcdvd.h"

sceCdlLOCCD *sceCdIntToPos(int sector, sceCdlLOCCD *pos) {
    int seconds;
    int minutes;

    sector += 150;
    pos->sector = (((sector % 75) / 10) << 4) + (sector % 75) % 10;
    seconds = sector / 75;
    pos->second = (((seconds % 60) / 10) << 4) + (seconds % 60) % 10;
    minutes = seconds / 60;
    pos->minute = ((minutes / 10) << 4) + minutes % 10;

    return pos;
}

int sceCdPosToInt(sceCdlLOCCD *p) {
    unsigned char min = p->minute;
    unsigned char sec = p->second;
    unsigned char sector = p->sector;

    return ((((min >> 4) * 10 + (min & 0xF)) * 60 + ((sec >> 4) * 10 + (sec & 0xF))) * 75 +
                   ((sector >> 4) * 10 + (sector & 0xF))) -
           150;
}
