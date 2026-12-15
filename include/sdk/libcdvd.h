/*
 * sdk/libcdvd.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (libcdvd.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SDK_LIBCDVD_H
#define SDK_LIBCDVD_H

/* The read mode sceCdRead and sceCdStream take. */
typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} sceCdRMode;

/* sceCdSearchFile copies 32 bytes. Its debug output reads the sector and byte count
   from the first two words, followed by the filename. */
typedef struct sceCdlFILE {
    unsigned int lsn;
    unsigned int size;
    unsigned char pad_08[24];
} sceCdlFILE;

typedef struct {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} sceCdlLOCCD;

struct sceCdCLOCK;

int sceCdBreak(void);
int sceCdDiskReady(int mode);
int sceCdGetDiskType(void);
int sceCdGetError(void);
int sceCdInit(int mode);
sceCdlLOCCD *sceCdIntToPos(int sector, sceCdlLOCCD *pos);
int sceCdMmode(int media);
int sceCdPosToInt(sceCdlLOCCD *p);
int sceCdRead(int lsn, int sectors, void *buf, sceCdRMode *mode); /* definition in sce/ */
int sceCdReadClock(struct sceCdCLOCK *clock); /* definition in sce/ */
int sceCdReadIOPm(int lsn, int sectors, void *buf, sceCdRMode *mode); /* definition in sce/ */
int sceCdSearchFile(struct sceCdlFILE *fp, const char *name); /* definition in sce/ */
int sceCdSeek(int lsn); /* definition in sce/ */
int sceCdStInit(int bufmax, int bankmax, void *buf); /* definition in sce/ */
int sceCdStRead(int sectors, void *buf, int mode, int *err); /* definition in sce/ */
int sceCdStSeek(int lsn); /* definition in sce/ */
int sceCdStStart(int lsn, sceCdRMode *mode); /* definition in sce/ */
int sceCdStStat(void); /* definition in sce/ */
int sceCdStStop(void); /* definition in sce/ */
int sceCdStatus(void);
int sceCdStream(
        int lsn, int sectors, void *buf, int cmd, sceCdRMode *mode); /* definition in sce/ */
int sceCdSync(int mode); /* definition in sce/ */
int sceCdSyncS(int mode); /* definition in sce/ */
int sceFsReset(void); /* definition in sce/ */
#endif /* SDK_LIBCDVD_H */
