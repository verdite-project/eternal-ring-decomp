/* The streaming audio RPC client and callback server. */
#ifndef SDK_LIBSDR_H
#define SDK_LIBSDR_H

#include "sdk/sifrpc.h"

typedef void (*SdrCallback)(void);
typedef void (*SdrChannelCallback)(int channel, int param);

extern sceSifDmaData sceSdrDma[20];
extern sceSifEndFunc sceSdrEndFunc;
extern sceSifRpcClientData sound_remote_client;
extern int sound_remote_buffer[16];
extern SdrCallback sceSdrCbA, sceSdrCbB, sceSdrCbC;
extern SdrChannelCallback sceSdrCbD, sceSdrCbE, sceSdrCbF;
extern int sceSdrCbG, sceSdrCbH, sceSdrCbI;
extern char sceSdrStack[0x1100];
extern char sceSdrRecv[0x40];

int sceSdRemoteInit(void);
int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int wait);
void sceSdRemoteSetEndFunc(sceSifEndFunc fn);
int sceSdRemote(int mode, ...);
int sceSdRemoteCallbackInit(int priority);
void _sdrCBThread(void *arg);
void *_sdrCB(int fno, void *buff, int size);
#endif
