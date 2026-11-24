#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern s32 Heap_AllocById(u32 a, u32 b);
extern void TransferQueue_Push(u32 a, s32 b, u8 *c, u32 d);
void func_0210285c(O *o)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = Heap_AllocById(10, o->f14);
    TransferQueue_Push(0x23, o->f1c, o->f18, o->f14);
}
