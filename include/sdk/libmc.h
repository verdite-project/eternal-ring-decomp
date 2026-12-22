/*
 * sdk/libmc.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (libmc.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SDK_LIBMC_H
#define SDK_LIBMC_H

#include "sdk/libvu0.h"

/* a file's date and time as the card stores it */
typedef struct sceMcStDateTime {
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime;

/* the 64-byte directory entry sceMcGetDir has the IOP fill, one per entry
   asked for */
typedef struct sceMcTblGetDir {
    sceMcStDateTime _Create; /* 0x00 */
    sceMcStDateTime _Modify; /* 0x08 */
    unsigned int FileSizeByte; /* 0x10 */
    unsigned short AttrFile; /* 0x14 */
    unsigned short Reserve1; /* 0x16 */
    unsigned int Reserve2; /* 0x18 */
    unsigned int PdaAplNo; /* 0x1C */
    unsigned char EntryName[32]; /* 0x20 */
} sceMcTblGetDir;

/* icon.sys, the save's description file the system browser reads: the colours and lights of the
   icon, the title (Shift-JIS) and the icon file names */
typedef struct sceMcIconSys {
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    sceVu0IVECTOR BgColor[4];
    sceVu0FVECTOR LightDir[3];
    sceVu0FVECTOR LightColor[3];
    sceVu0FVECTOR Ambient;
    unsigned char TitleName[68];
    unsigned char FnameView[64];
    unsigned char FnameCopy[64];
    unsigned char FnameDel[64];
    unsigned char Reserve3[512];
} sceMcIconSys;

int sceMcChdir(int port, int slot, char *name, char *pwd); /* definition in sce/ */
int sceMcClose(int arg); /* definition in sce/ */
int sceMcDelete(int port, int slot, char *name); /* definition in sce/ */
int sceMcFlush(int arg); /* definition in sce/ */
int sceMcFormat(int port, int slot); /* definition in sce/ */
int sceMcGetDir(int port, int slot, char *name, int flags, int nblk,
        struct sceMcTblGetDir *table); /* definition in sce/ */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcInit(void);
int sceMcMkdir(int port, int slot, char *name); /* definition in sce/ */
int sceMcOpen(int port, int slot, char *name, int flags); /* definition in sce/ */
int sceMcRead(int fd, void *buf, int len); /* definition in sce/ */
int sceMcSeek(int fd, int offset, int origin); /* definition in sce/ */
int sceMcSync(int mode, int *cmd, int *result); /* definition in sce/ */
int sceMcUnformat(int port, int slot); /* definition in sce/ */
int sceMcWrite(int fd, void *buf, int len);
#endif /* SDK_LIBMC_H */
