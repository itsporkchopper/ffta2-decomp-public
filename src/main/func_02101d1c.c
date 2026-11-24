#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern void TransferQueue_Push(u32 a, u32 b, u8 *c, u32 d);
void func_02101d1c(O *o)
{
    if (o->f18 != -1) {
        return;
    }
    o->f18 = 0;
    TransferQueue_Push(0x1e, 0, o->f14, o->f10);
}
