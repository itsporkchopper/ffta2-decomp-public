#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
typedef struct { u32 f0, f4, f8, fc, f10; } E;
typedef struct { u8 p[0x10]; s16 f10; } O;
extern W *func_020fad98(void *);
extern u32 func_020fa7c8(u8);
extern s16 func_02022ca0(u32, u32, u32);
extern void func_02022db0(s16);
void func_020fa81c(O *o, u32 on, u32 set)
{
    if (on != 0) {
        if (o->f10 == 0) {
            u32 x = func_020fa7c8(func_020fad98(o)->c);
            W *p = func_020fad98(o);
            W *q = func_020fad98(o);
            o->f10 = func_02022ca0(x, p->a, q->b);
        }
    } else if (o->f10 != 0) {
        func_02022db0(o->f10);
        o->f10 = 0;
    }
    if (set != 0) {
        func_020fad98(o)->f = on;
    }
}
