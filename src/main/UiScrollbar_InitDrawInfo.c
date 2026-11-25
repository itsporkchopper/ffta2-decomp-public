#include "types.h"

typedef struct D { s32 w0; u8 pad4[4]; u8 b8; u8 b9; s16 ha; s16 hc; } D;
typedef struct Sr { u8 pad0[0x68c]; u8 b68c, b68d, b68e, b68f; u8 pad690[9]; u8 b699; } Sr;
extern void MI_CpuFill8(void *, u32, u32);

#pragma opt_propagation off
void UiScrollbar_InitDrawInfo(D *d, Sr *s)
{
    u32 v;
    MI_CpuFill8(d, 0, 0x10);
    v = -300;
    d->w0 = v;
    if (s == 0) {
        d->hc = v >> 16;
        return;
    }
    d->b8 = s->b699;
    d->ha = s->b68c;
    d->b9 = s->b68d;
    d->hc = s->b68e - s->b68f;
}
