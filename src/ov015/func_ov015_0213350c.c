#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G data_ov015_02133680;
extern s32 func_020b204c(u32 a);

s32 func_ov015_0213350c(void)
{
    G *g = &data_ov015_02133680;
    if (g->d != 0) {
        if (func_020b204c(g->d) == 0) return 0;
        g->d = 0;
    }
    return 1;
}
