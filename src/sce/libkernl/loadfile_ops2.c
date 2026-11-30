/* libkernl.a(eeloadfile.o): sceSifLoadModule and _sceSifLoadElfPart (0x001D3770..0x001D3880). */
typedef struct sceSifRpcClientData {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    void (*endFunc)(void *);
    void *endParam;
    unsigned int serve;
} sceSifRpcClientData;

int sceSifCallRpc(sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode,
                  void *sendbuf, int ssize, void *recvbuf, int rsize, void (*end_func)(void *),
                  void *end_param);
char *strncpy(char *dst, const char *src, unsigned int n);
int _lf_bind(void);
int _sceSifLoadModule(char *name, int arglen, char *args, int rpcno);

struct lf_pkt {
    int ret;
    int ep;
    char name[0xFC];
    char arg[0xFC];
};

extern sceSifRpcClientData sceLfCd;
extern struct lf_pkt sceLfBuf;

int sceSifLoadModule(const char *name, int arglen, const char *args)
{
    return _sceSifLoadModule((char *)name, arglen, (char *)args, 0);
}

int _sceSifLoadElfPart(const char *name, const char *sec, int *out, int rpcno)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    strncpy(sceLfBuf.name, name, 0xFC);
    sceLfBuf.name[0xFB] = '\0';
    strncpy(sceLfBuf.arg, sec, 0xFC);
    sceLfBuf.arg[0xFB] = '\0';
    if (sceSifCallRpc(&sceLfCd, rpcno, 0, &sceLfBuf, 0x200, &sceLfBuf, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    if (sceLfBuf.ret == 0) {
        return 0xFFFEFFFD;
    }
    out[0] = sceLfBuf.ret;
    out[1] = sceLfBuf.ep;
    return 0;
}
