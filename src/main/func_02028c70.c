#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { u8 pad0[0xe0]; u8 *p; u8 pad1[0xc]; s32 f0; } S;

extern s32 func_020286b0(void *self);
extern s32 func_02029ee4(void *a, void *b, void *c, void *d);
extern s32 func_ov000_01ffeff4(void *p, s32 a);
extern void func_ov000_01ffe980(void *a, void *b);
extern void func_ov000_01ffe444(void *a, s32 b);
extern void func_ov000_01ffe94c(void *a, void *b);
extern void func_02028874(void *self, void *v);

s32 func_02028c70(S *self, s32 msg)
{
    u8 *p = self->p;
    s32 r;
    V b;
    V a;
    if (func_020286b0(self) == 0) return 1;
    if (func_02029ee4(p + 0xbc, self, (u8 *)self + 0xfc, &b) == 0) return 0;
    if (func_02029ee4(p + 0x140, self, (u8 *)self + 0x148, &a) == 0) return 0;
    r = func_ov000_01ffeff4(p + 0xac, self->f0);
    func_ov000_01ffe980(&a, &b);
    func_ov000_01ffe444(&a, r);
    func_ov000_01ffe94c(&b, &a);
    func_02028874(self, &b);
    return 1;
}
