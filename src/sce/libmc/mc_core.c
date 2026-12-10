/* libmc.a member libmc.o: _lmcGetClientPtr (0x001E2E58..0x001E2E7C). */
#include "sdk/sifrpc.h"

extern int sceMcFunc;
extern sceSifRpcClientData sceMcClient;
extern char sceMcRdata[0x40];

void *_lmcGetClientPtr(int *rdata, int *func) {
    rdata[0] = (int)sceMcRdata;
    func[0] = (int)&sceMcFunc;

    return &sceMcClient;
}
