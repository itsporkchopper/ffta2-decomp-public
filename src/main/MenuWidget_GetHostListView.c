#include "types.h"
extern struct { u8 *p; u8 *q; } data_02131b7c;
extern s32 func_ov007_0213e604(u8 *, u32);
u32 MenuWidget_GetHostListView(u32 a)
{
    s32 r;
    if (data_02131b7c.p == 0) return 0;
    if (a >= 6) return 0;
    r = func_ov007_0213e604(data_02131b7c.p + 0x88, a);
    if (r == 5) return 0;
    return (data_02131b7c.q + r)[6];
}
