#include "types.h"

typedef struct O { u32 f0, f4; void *f8; u32 fc, f10; u8 pad[0xa4]; u8 f0b : 1; } O;
typedef struct P { u32 f0, f4, f8; } P;
extern void *func_02086094(s32 a, s32 b);
extern void func_020e7118(void *p);
extern P *func_0201db30(s32 a, void (*fn)(void), s32 b, s32 c);
extern void func_02085864(void *o, void *d);
extern void func_020e72e0(void);
extern u8 data_021316e8;

void func_020e7ba0(u32 a, u32 b, u32 c, u32 d)
{
    O *o;
    P *p;
    o = func_02086094(3, 0xbc);
    func_020e7118(o);
    o->f8 = func_0201db30(3, func_020e72e0, 0x1000, 0xb9);
    ((P *)o->f8)->f8 = (u32)o;
    o->f10 = d;
    if (a != 0) {
        o->fc = a;
        o->f0b = 0;
    } else {
        o->fc = c | (b << 16);
        o->f0b = 1;
    }
    func_02085864(o, &data_021316e8);
}
