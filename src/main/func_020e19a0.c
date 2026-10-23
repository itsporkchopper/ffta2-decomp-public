#include "types.h"

extern s32 func_020a3b14(void *a);
extern s32 func_020a3b34(void *a, s32 i);

s32 func_020e19a0(void *a, s32 *out, s32 max)
{
    s32 n;
    s32 i;
    if (a == 0) {
        return 0;
    }
    n = func_020a3b14(a);
    if (out != 0) {
        i = 0;
        goto cond;
    body:
        if (i >= max) {
            goto end;
        }
        out[i] = func_020a3b34(a, i) + 1;
        i++;
    cond:
        if (i < n) {
            goto body;
        }
    }
end:
    return n;
}
