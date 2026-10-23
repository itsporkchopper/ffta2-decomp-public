#include "types.h"

typedef struct { void *head; u16 h4; s16 n; } A;

extern s32 func_020b79d0(s32, void *, void *, s32);
extern void *func_020415d8(void *, void *);
extern u16 func_020416a4(void *);

#pragma opt_strength_reduction off
void func_020c9f64(void *x, A *a, s32 y)
{
    u8 buf[0x400];
    s32 n = func_020b79d0(0x80, buf, x, y);
    s32 i = 0;
    s32 j;
    u8 *e;
    u8 *ent;
    u32 id;
    goto ocond;
obody:
    e = (u8 *)a + i * 0x1c;
    id = *(u16 *)(buf + i * 8);
    j = 0;
    goto icond;
ibody:
    ent = (u8 *)a + 8 + j * 0x1c;
    if (*(u16 *)(ent + 0x10) == id && e[0x21] == 0) {
        a->head = func_020415d8(a->head, ent);
        goto next;
    }
    j++;
icond:
    if (j < ((volatile A *)a)->n) goto ibody;
next:
    i++;
ocond:
    if (i < n) goto obody;
    a->h4 = func_020416a4(a->head);
}
#pragma opt_strength_reduction reset
