#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

#pragma opt_strength_reduction off
void func_ov004_0213a468(A *arg)
{
    u8 *b;
    int i;

    for (;;) {
        b = data_ov004_0213e0c8.p;
        i = 0;
        goto cond;
body:
        if (*(u32 *)(b + 0xa58 + i * 0x18) != 0) goto chk;
        i++;
cond:
        if (i < 0x20) goto body;
chk:
        if (i == 0x20) return;
        arg->cb(1);
    }
}
