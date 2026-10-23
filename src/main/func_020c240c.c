#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void func_01ff9218(void *, const char *, ...);

typedef struct { s32 f0; s16 f4; } H;
extern void *data_02131168;
extern H *func_020c9ef4(void *);
extern s16 func_020416a4(s32);
s32 func_020c240c(S *s)
{
    H *h = func_020c9ef4(data_02131168);
    h->f4 = func_020416a4(h->f0);
    s->f208 = h->f4;
    return 2;
}
