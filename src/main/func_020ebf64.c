#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; } O;
extern u8 *func_020672ec(void);
extern void func_0201dcb8(void *);
extern void *func_0203a800(void *);
extern void func_0201f188(void *);
void func_020ebf64(O *o)
{
    u8 *s;
    void *t;
    s32 v;
    if (o->f8 != 0) func_0201dcb8(o->f8);
    if (o->f0 != 0) {
        t = func_0203a800(o->f0);
        if (t != 0) func_0201f188(t);
    }
    s = func_020672ec();
    v = *(s8 *)(s + 0xc93c);
    *(u8 *)(s + 0xc93c) = v - 1;
}
