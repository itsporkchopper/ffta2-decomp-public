#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *a, s32 b);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
s32 func_02102514(O *o)
{
    if (o->f18 == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(o->f18, o->f1c) == 0) {
        if (o->a == 0) {
            if (o->b == 1) {
                Mem_FreeAny(o->f18);
            } else if (o->c == 1) {
                ResourceHeap_Free(4, o->f18);
            } else {
                Mem_FreeThunk(o->f18);
            }
            o->f18 = 0;
        }
        return 1;
    }
    return 0;
}
