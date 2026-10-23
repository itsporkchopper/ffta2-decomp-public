#include "types.h"

typedef struct { u8 pad[7]; u8 f7; } E;

extern s32 func_020c4b88(E *a, E *b);
extern s32 func_020c4b6c(E *a, E *b);

s32 func_020c4ba4(E *a, E *b)
{
    u32 aa, bb;
    s32 r = func_020c4b88(a, b);
    if (r == 0) {
        r = func_020c4b6c(a, b);
    }
    if (r != 0) {
        return r;
    }
    bb = b->f7;
    aa = a->f7;
    if (aa > bb) {
        return -1;
    }
    if (aa < bb) {
        return 1;
    }
    return r;
}
