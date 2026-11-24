#include "types.h"

extern s32 func_020286b0(void *self);
extern s32 Curve_EvaluateAttachedPosition(void *a, void *b, void *c, void *d);
extern void func_02028874(void *self, void *v);

typedef struct { u8 pad[0xe0]; u8 *p; } S;

s32 func_02029484(S *self, s32 msg)
{
    u32 v[4];
    u8 *p = self->p;
    if (func_020286b0(self) == 0) return 1;
    if (Curve_EvaluateAttachedPosition(p + 0xac, self, (u8 *)self + 0xfc, v) == 0) return 0;
    func_02028874(self, v);
    return 1;
}
