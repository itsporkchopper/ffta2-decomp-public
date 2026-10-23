#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u32 f18; s32 f1c; u32 a:1; u32 b:1; } O;
extern s32 func_02020000(void);
extern void func_0201ffe8(u32 h);
extern void func_02009650(void *src, void *dst, u32 n);
extern u32 func_02030214(u32 a, u32 b);
extern u32 func_020860d4(u32 a);
extern u32 func_02086094(u32 a, u32 n);
extern void func_02030454(void *p);
s32 func_02101f58(O *o)
{
    if (o->f0 == 0) {
        return 1;
    }
    if (func_02020000() != 0) {
        func_0201ffe8(o->f0);
        o->f0 = 0;
        func_02009650(o->f4, &o->f8, 4);
        func_02009650(o->f4 + 4, &o->fc, 4);
        func_02009650(o->f4 + 8, &o->f10, 4);
        func_02009650(o->f4 + 12, &o->f14, 4);
        if (o->a == 1) {
            o->f18 = func_02030214(o->f14, 0);
        } else if (o->b == 1) {
            o->f18 = func_020860d4(o->f14);
        } else {
            o->f18 = func_02086094(5, o->f14);
        }
        func_02009650(o->f4 + 16, (void *)o->f18, o->f14);
        o->f1c = -1;
        func_02030454(o->f4);
        o->f4 = 0;
        return 1;
    }
    return 0;
}
