#include "types.h"

typedef struct { void *head; u16 h4; s16 n; } A;

extern s32 func_02046e88(s32);
extern void *func_020415d8(void *, void *);
extern u16 func_020416a4(void *);

#pragma opt_strength_reduction off
void func_020ca010(A *a)
{
    s32 i = 0;
    s32 o;
    goto cond;
body:
    o = i * 0x1c;
    if (func_02046e88(*(u16 *)((u8 *)a + o + 0x18)) != 0 && *((u8 *)a + o + 0x21) == 0) {
        a->head = func_020415d8(a->head, (u8 *)a + 8 + o);
    }
    i++;
cond:
    if (i < ((volatile A *)a)->n) goto body;
    a->h4 = func_020416a4(a->head);
}
#pragma opt_strength_reduction reset
