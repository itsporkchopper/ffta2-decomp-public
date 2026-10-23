#include "types.h"

typedef struct { u8 p0[0x10]; u16 h10; u8 p1[7]; u8 b19; u8 p2[2]; } E;
typedef struct { void *head; u16 h4; s16 n; E e[1]; } A;
extern s32 func_020b79d0(s32, void *, void *, s32);
extern void *func_020415d8(void *, void *);
extern u16 func_020416a4(void *);

#pragma opt_strength_reduction off
void func_020c9f64(void *x, A *a, s32 y)
{
    u8 buf[0x400];
    s32 n;
    s32 i;
    u8 *ee;
    u32 id;
    E *ent;
    s32 j;
    n = func_020b79d0(0x80, buf, x, y);
    i = 0;
    goto ocond;
obody:
    ee = (u8 *)a + i * 0x1c;
    id = *(u16 *)(buf + i * 8);
    j = 0;
    goto icond;
ibody:
    ent = &a->e[j];
    if (ent->h10 == id && ee[0x21] == 0) {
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
