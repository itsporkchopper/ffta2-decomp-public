#include "types.h"

typedef struct Ops {
    u32 f0;
    s32 (*conv)(void *, u32);
} Ops;

extern struct { u32 a; u32 b; Ops *ops; } data_0211bbe4;

s32 func_02011d70(void *buf, u32 ch)
{
    return data_0211bbe4.ops->conv(buf, ch);
}
