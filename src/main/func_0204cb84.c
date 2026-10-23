#include "types.h"
#pragma opt_strength_reduction off

typedef struct E { u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x12]; u32 f1c; u8 pad2[4]; u8 e[1]; } N;
extern N *data_021299d0;

s32 func_0204cb84(s32 id)
{
    N *n = data_021299d0;
    u8 *b;
    s32 i;
    goto pc;
pb:
    if (id == n->id) {
        if (n->f1c != 0) return 0;
        i = 0;
        b = (u8 *)n + 0x26 - 2;
        b = (u8 *)n + 0x26;
        goto lc;
    body:
        if (((E *)(b + i * 4))->low != 0) return 0;
        i++;
    lc:
        if (((E *)(b + i * 4))->flag == 1) goto body;
        return 1;
    }
    n = n->next;
pc:
    if (n != 0) goto pb;
    return 0;
}
