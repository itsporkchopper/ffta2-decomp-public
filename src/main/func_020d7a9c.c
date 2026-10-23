#include "types.h"
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *v; } V;
typedef struct { u8 pad[0x2d0]; V *f2d0; } S;
extern u8 *func_020672ec(void);
s32 func_020d7a9c(S *s)
{
    V *q = s->f2d0;
    for (;;) {
        if (*(s32 *)(func_020672ec() + 0x3dd0) == 0) break;
        q->v->f(1);
    }
    return 2;
}
