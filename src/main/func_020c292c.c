#include "types.h"
typedef struct { u8 pad[0xc]; s32 (*fn)(s32); } O;
typedef struct { s32 f0; s32 f4; } T;
extern void func_02006be8(void *);
extern s32 func_0201fa04(s32);
extern s32 func_0201fe38(void *);
extern s32 func_0201fea0(s32);
extern void func_0201ffe8(s32);
extern s32 func_020427d8(void);
extern void func_0201ff60(s32, s32, s32);
extern s32 func_02020000(s32);
s32 func_020c292c(O *o, s32 a, s32 b, T *t)
{
    u8 buf[0x104];
    s32 r;
    func_02006be8(buf);
    while (func_0201fa04(o->fn(1)) == 0) {
    }
    t->f0 = func_0201fe38(buf);
    r = func_0201fea0(t->f0);
    if (r == 0) {
        func_0201ffe8(t->f0);
        t->f0 = 0;
        return func_020c292c(o, a, b, t);
    }
    t->f4 = func_020427d8();
    func_0201ff60(t->f0, t->f4, r);
    do {
        o->fn(1);
    } while (func_02020000(t->f0) == 0);
    func_0201ffe8(t->f0);
    t->f0 = 0;
    r = t->f4;
    t->f4 = 0;
    return r;
}
