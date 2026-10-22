#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern struct {
    E e[32];
    s32 n;
} data_02127d0c;
extern void func_020276fc(s32);

void func_020219fc(s32 key)
{
    s32 i;
    E *p;

    i = 0;
    goto cond;
body:
    p = &data_02127d0c.e[i];
    if (p->a == 0) {
        return;
    }
    if (p->a == key) {
        func_020276fc(p->b);
        goto cond2;
    body2:
        data_02127d0c.e[i++] = data_02127d0c.e[i];
    cond2:
        if (i < 31) goto body2;
        data_02127d0c.e[31].a = 0;
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
