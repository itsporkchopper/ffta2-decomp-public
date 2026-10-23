#include "types.h"

typedef struct S {
    void *f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
    u8 fb;
} S;

extern S data_02130f98[4];

S *func_020b4d38(void *p)
{
    S *s = data_02130f98;
    s32 i = 0;

    goto cond;
body:
    if (s->f8 == 0) {
        s->f0 = p;
        s->f4 = 0;
        s->f8 = 1;
        s->f9 = 0;
        s->fa = 0;
        return s;
    }
    i++;
    s++;
cond:
    if (i < 4) goto body;
    return 0;
}
