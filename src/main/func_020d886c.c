#include "types.h"
extern s32 func_0206dd80(void);
typedef struct { void (*f[4])(s32); } V;
typedef struct { V *v; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d886c(S *s)
{
    W *w = s->f2d0;
    for (;;) {
        if (func_0206dd80() == 0) break;
        w->v->f[3](1);
    }
    return 2;
}
