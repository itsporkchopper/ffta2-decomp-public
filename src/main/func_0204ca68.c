#include "types.h"
#pragma opt_strength_reduction off

typedef struct E { u8 v; u8 p; u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x1a]; E e[1]; } N;
extern N *data_021299d0;

void func_0204ca68(s32 id, s32 i, s32 d)
{
    u8 *b;
    s32 k;
    N *n = data_021299d0;
    goto pc;
pb:
    if (id == n->id) {
        b = (u8 *)n + 0x24;
        goto lc;
    body:
        k = i * 4;
        if (n->e[i].flag == 1) {
            b[k] += d;
        }
        i++;
    lc:
        if (i < 0x3e) goto body;
        return;
    }
    n = n->next;
pc:
    if (n != 0) goto pb;
}
