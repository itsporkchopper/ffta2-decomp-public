#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x1e0]; void *f1e0; } O;
extern E *func_020fa794(void *);
extern void func_02009594(void *, u32, u32);
extern u32 func_020fad24(u32);
extern void func_020fa81c(E *, u32, u32);
extern void *func_020415d8(void *, E *);
E *func_020fa8f4(O *o, u32 k)
{
    E *e = func_020fa794(o);
    if (e == 0) return 0;
    func_02009594(e, 0, 0x14);
    e->fc = k;
    e->f8++;
    func_020fa81c(e, func_020fad24(k), 0);
    o->f1e0 = func_020415d8(o->f1e0, e);
    return e;
}
