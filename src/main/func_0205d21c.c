#include "types.h"
typedef struct Nd { struct Nd *next; u32 f4, f8; u32 fc; u32 f10; } Nd;
typedef struct { u8 pad[0x74]; Nd *f74; Nd *f78; Nd *f7c; u8 pad2[0x5a]; u16 fda; } O;
extern u32 func_02062378(O *o, u32 x, BOOL f);
extern Nd *func_02041624(Nd *l, u32 k);
extern Nd *func_020415ec(Nd *l, Nd *n);
extern Nd *func_020415d8(Nd *l, Nd *n);
extern void func_0205d178(void *a, O *o);
extern void func_0205d0d4(void *a, O *o);

s32 func_0205d21c(void *a, O *o, u32 x)
{
    u32 k;
    Nd *n;
    k = func_02062378(o, x, (o->fda & 4) != 0);
    if (o->f74 != 0 && o->f74->fc != (x | (k << 16))) return 0;
    n = func_02041624(o->f7c, x);
    if (n != 0) {
        o->f7c = func_020415ec(o->f7c, n);
        func_0205d178(a, o);
        o->f7c = func_020415d8(o->f7c, n);
    } else {
        n = func_02041624(o->f78, x | (k << 16));
        if (n != 0) {
            o->f78 = func_020415ec(o->f78, n);
            func_0205d0d4(a, o);
            o->f78 = func_020415d8(o->f78, n);
        }
    }
    return 1;
}
