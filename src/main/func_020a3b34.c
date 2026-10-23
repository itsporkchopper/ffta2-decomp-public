#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad[4]; u16 n; } O;
u8 *func_020a3b34(u8 *o, s32 k) {
    u32 off;
    u32 idx;
    u8 i;
    u32 n;
    if (k == 0xf) {
        return 0;
    }
    idx = ((O *)o)->n << 2;
    idx += 6;
    off = *(u16 *)(o + idx);
    if (off == 0) {
        return 0;
    }
    o = o + off + 1;
    i = 0;
    goto cond;
body:
    n = o[0];
    i = i + 1;
    o += n + 1;
cond:
    if (i < k) goto body;
    return o;
}
