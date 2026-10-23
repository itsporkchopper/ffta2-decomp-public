#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern s32 func_02020000(void);
extern void func_0201ffe8(u32 h);
extern void func_02009650(void *src, void *dst, u32 n);
extern u8 *func_02086094(u32 a, u32 n);
extern void func_02030454(void *p);
s32 func_02101c54(O *o)
{
    u32 a;
    if (o->f0 == 0) {
        return 1;
    }
    if (func_02020000() != 0) {
    a = 5;
    if (o->f20 & 1) {
        a = o->f1c;
    }
    func_0201ffe8(o->f0);
    o->f0 = 0;
    func_02009650(o->f4, &o->f8, 4);
    func_02009650(o->f4 + 4, &o->fc, 4);
    func_02009650(o->f4 + 8, &o->f10, 4);
    o->f14 = func_02086094(a, o->f10);
    func_02009650(o->f4 + 12, o->f14, o->f10);
    o->f18 = -1;
    func_02030454(o->f4);
    o->f4 = 0;
    return 1;
    }
    return 0;
}
