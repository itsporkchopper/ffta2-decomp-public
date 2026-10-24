#include "types.h"

typedef struct O { u8 pad[0x10]; u32 f10, f14; u16 f18; u16 pad2; u32 f1c, f20, f24, f28, f2c; } O;
extern void func_020e858c(O *o);
extern void func_02009650(void *dst, void *src, u32 n);
extern void *func_02030214(u32 a, s32 b);
extern void *func_02030338(u32 a, s32 b);

u8 *func_020e8690(O *o, u8 *out)
{
    func_020e858c(o);
    func_02009650(out, &o->f10, 4);
    func_02009650(out + 4, &o->f14, 4);
    func_02009650(out + 8, &o->f18, 2);
    func_02009650(out + 10, &o->f1c, 4);
    out += 14;
    if (o->f18 == 8) {
        o->f20 = (u32)func_02030214(0x200, 0);
        o->f24 = (u32)func_02030214(0x200, 0);
        func_02009650(out, (void *)o->f20, 0x200);
        out += 0x200;
        o->f28 = (u32)func_02030338(o->f1c, 2);
        func_02009650(out, (void *)o->f28, o->f1c);
        out += o->f1c;
    } else {
        o->f2c = (u32)func_02030338(o->f1c, 2);
        func_02009650(out, (void *)o->f2c, o->f1c);
        out += o->f1c;
    }
    return out;
}
