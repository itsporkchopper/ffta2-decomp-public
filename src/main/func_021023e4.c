#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern void func_020835a4(u32 a, u32 b, u8 *c, u32 d);
void func_021023e4(O *o, u32 a)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = 0;
    func_020835a4(a + 0x18, 0, o->f18, o->f14);
}
