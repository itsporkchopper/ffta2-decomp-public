#include "types.h"

void Array_CopySwappedPairs32(u32 *in, u32 *out, s32 n) {
    s32 i = 0;
    goto cond;
body:
    out[0] = in[1];
    i++;
    out[1] = in[0];
    in += 2;
    out += 2;
cond:
    if (i < n) goto body;
}
