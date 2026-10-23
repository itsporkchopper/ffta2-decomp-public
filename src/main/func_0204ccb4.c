#include "types.h"
#pragma opt_strength_reduction off

typedef struct E { u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; } N;
extern N *data_021299d0;

void func_0204ccb4(s32 id, u16 v)
{
    N *n;
    u8 *b;
    s32 i;
    s32 k;
    if (id == -1) return;
    n = data_021299d0;
    goto pc;
pb:
    if (id == n->id) {
        i = 0;
        b = (u8 *)n + 0x26;
        goto lc;
    body:
        ((E *)(b + k))->mid = v;
        i++;
    lc:
        k = i * 4;
        if (((E *)(b + k))->flag == 1) goto body;
        return;
    }
    n = n->next;
pc:
    if (n != 0) goto pb;
}
