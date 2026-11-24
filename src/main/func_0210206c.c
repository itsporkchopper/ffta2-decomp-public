#include "types.h"
typedef struct { u32 pad[5]; u32 f14; u8 *f18; s32 f1c; u32 a:1; u32 b:1; } O;
extern s32 SubBgChar_AllocBytes(u32 a, u32 b);
extern void TransferQueue_Push(u32 a, s32 b, u8 *c, u32 d);
void func_0210206c(O *o, u32 a)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = SubBgChar_AllocBytes(a, o->f14);
    TransferQueue_Push(a + 0x14, o->f1c, o->f18, o->f14);
}
