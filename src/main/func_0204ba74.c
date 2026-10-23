#include "types.h"

typedef struct { u16 a, b, c; } R;
extern const u8 data_0211c388[];
extern const u8 data_0211c338[];
extern s32 func_020a370c(const void *p);
extern R *func_020a38e8(s32 a, s32 b);

u8 func_0204ba74(s32 i)
{
    R *r;
    s32 h = func_020a370c(data_0211c388);
    r = func_020a38e8(h, data_0211c338[i]);
    return r ? r->c : 0;
}
