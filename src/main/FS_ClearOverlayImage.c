#include "types.h"

typedef struct O {
    u32 f0;
    u8 *f4;
    u32 f8;
    u32 fc;
} O;

extern void IC_InvalidateRange(u8 *, u8 *);
extern void DC_InvalidateRange(u8 *, u8 *);
extern void MI_CpuFill8(u8 *, u32, u32);

void FS_ClearOverlayImage(O *o)
{
    u8 *a = o->f4;
    u32 b = o->f8;
    u8 *c = (u8 *)(b + o->fc);

    IC_InvalidateRange(a, c);
    DC_InvalidateRange(a, c);
    MI_CpuFill8(a + b, 0, (u32)c - b);
}
