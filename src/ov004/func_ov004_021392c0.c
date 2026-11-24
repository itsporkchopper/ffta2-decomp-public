#include "types.h"

typedef struct { u32 a[3]; void (*fn)(int); } S;
extern int ItemIcon_GetBankIndex(int);
extern int func_0204bb00(int, int);

int func_ov004_021392c0(S *s, int h)
{
    int r = -1;
    if (h != 0) {
        r = ItemIcon_GetBankIndex(h);
        goto cond;
body:
        s->fn(1);
cond:
        if (func_0204bb00(h, 0) == 0) goto body;
    }
    return r;
}
