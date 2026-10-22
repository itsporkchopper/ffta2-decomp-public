#include "types.h"

typedef struct O {
    u32 f0;
    u8 *f4;
    u32 f8;
    u32 fc;
} O;

extern void func_02007bb8(u8 *, u8 *);
extern void func_02007b44(u8 *, u8 *);
extern void func_02009594(u8 *, u32, u32);

void func_0200c83c(O *o)
{
    u8 *a = o->f4;
    u32 b = o->f8;
    u8 *c = (u8 *)(b + o->fc);

    func_02007bb8(a, c);
    func_02007b44(a, c);
    func_02009594(a + b, 0, (u32)c - b);
}
