#include "types.h"

typedef struct O {
    u8 pad0[0x7c];
    u32 f7c;
    u8 f80, f81, f82, f83;
    u8 pad84[0x14];
    u32 f98;
    u32 f9c;
    u8 fa0, fa1, fa2, fa3;
    u32 fa4;
    u32 fa8;
} O;

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void UiWindow_ResetRequestState(O *o)
{
    o->f7c = 0;
    o->f80 = 0xff;
    o->f81 = 0xff;
    o->f98 = 0;
    MI_CpuFill8((u8 *)o + 0x88, 0, 0x10);
    o->f9c = 0;
    o->fa0 = 0;
    o->fa1 = 0;
    o->fa2 = 0;
    o->fa3 = 0;
    o->fa4 = 0;
    o->fa8 = 0;
    o->f82 = 0xff;
}
