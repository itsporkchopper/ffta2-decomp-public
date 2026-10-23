#include "types.h"

u32 func_0208592c(u32 base, u32 exp)
{
    u32 i;
    u32 r = 1;
    if (exp == 0) {
        return 1;
    }
    i = 0;
    goto cond;
body:
    r = r * base;
    i++;
cond:
    if (i < exp) goto body;
    return r;
}
