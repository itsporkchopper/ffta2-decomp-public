#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern s32 data_027e1338[];
extern s32 data_027e1328[];
extern s32 data_027e1348[];
extern s32 data_027e1358[];

void func_ov000_01ffd29c(V4 *src, s32 *out)
{
    V4 l;
    s32 i;
    l = *src;
    i = 0;
    goto cond;
body:
    out[i] = data_027e1358[i] + (fxm(data_027e1348[i], l.z) + (fxm(data_027e1328[i], l.x) + fxm(data_027e1338[i], l.y)));
    i++;
cond:
    if (i < 3) goto body;
}
