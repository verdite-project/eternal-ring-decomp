/* libm.a member wf_acos.o (0x001E3FB8..0x001E40B4). */
#include "sdk/math.h"
#include <errno.h>
#include <math_private.h>

#define DOMAIN 1
#define EDOM 33

float acosf(float x) {
    float z;
    struct exception exc;

    z = __ieee754_acosf(x);
    if (_LIB_VERSION == _IEEE_ || isnanf(x)) {
        return z;
    }

    if (fabsf(x) > (float)1.0) {
        /* acosf(|x|>1) */
        exc.type = DOMAIN;
        exc.name = "acosf";
        exc.err = 0;
        exc.arg1 = exc.arg2 = (double)x;
        exc.retval = 0.0;
        if (_LIB_VERSION == _POSIX_) {
            *__errno() = EDOM;
        } else if (!matherr(&exc)) {
            *__errno() = EDOM;
        }

        if (exc.err != 0) {
            *__errno() = exc.err;
        }

        return (float)exc.retval;
    } else {
        return z;
    }
}
