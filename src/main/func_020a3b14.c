#include "types.h"
typedef struct { u8 pad[4]; u16 n; } O;
u32 func_020a3b14(u8 *o) {
    u32 idx;
    u32 off;
    idx = ((O *)o)->n << 2;
    idx += 6;
    off = *(u16 *)(o + idx);
    if (off == 0) {
        return 0;
    }
    return o[off];
}
