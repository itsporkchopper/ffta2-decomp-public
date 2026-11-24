#include "types.h"

typedef struct {
    u8 pad[0xc];
    u32 w0c;
    u8 pad2[0x30 - 0x10];
} Req;

extern void MI_CpuFill8(void *, u32, u32);
extern s32 func_0202443c(Req *);
extern s32 EfxPool_StartSequence(u32, u32);

s32 func_02024c50(u32 a)
{
    Req q;

    MI_CpuFill8(&q, 0, 0x30);
    q.w0c = a;
    if (func_0202443c(&q) == 0) {
        return 0;
    }
    return EfxPool_StartSequence(a, 1);
}
