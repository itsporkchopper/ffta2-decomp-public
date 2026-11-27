#include "types.h"

typedef struct { u8 a, b, c; s8 d, e, f; } E;

extern E *func_020bce08(s32);
extern void func_02022fac(u8, u8, u8, s8, s32, s32);

void EfxAux_UpdateSavedNodePositions(void)
{
    s32 i = 0;
    goto cond;
body:
    {
        E *p = func_020bce08(i);
        if (p) func_02022fac(p->a, p->b, p->c, p->d, p->e, p->f);
    }
    i++;
cond:
    if (i < 10) goto body;
}
