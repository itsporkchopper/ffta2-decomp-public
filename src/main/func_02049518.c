#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
typedef struct { u16 a; u16 b; u32 c; O *d; } W;
extern void func_02049464(void);
extern W *func_0201db30(u32 a, void (*f)(void), u32 b);
extern void func_0201dcf4(O *o);
void func_02049518(O *o, u16 a, u16 b, u32 c, u32 e)
{
    W w;
    *(W **)((u8 *)func_0201db30(5, func_02049464, 0x100) + 8) = &w;
    w.d = o;
    w.a = a;
    w.b = b;
    w.c = e;
    func_0201dcf4(o);
    o->f(1);
}
