#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 p0[0x10]; u16 h10; u8 p1[7]; u8 b19; u8 p2[2]; } E;
typedef struct { void *head; u16 h4; s16 n; E e[1]; } A;
extern s32 Unit_BuildUsableFilteredLoadoutAbilityRows(s32, void *, void *, s32);
extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

void Battle_PrependMatchingLoadoutAiAbilityEntries(void *x, A *a, s32 y)
{
    E *base;
    u8 buf[0x400];
    s32 n;
    s32 i;
    A *ee;
    u32 id;
    E *ent;
    s32 j;
    n = Unit_BuildUsableFilteredLoadoutAbilityRows(0x80, buf, x, y);
    base = a->e;
    i = 0;
    goto ocond;
obody:
    j = 0;
    goto icond;
ibody:
    id = *(u16 *)(buf + i * 8);
    ee = (A *)((u8 *)a + i * sizeof(E));
    ent = &base[j];
    if (ent->h10 == id && ee->e[0].b19 == 0) {
        a->head = List_Prepend(a->head, ent);
        goto next;
    }
    j++;
icond:
    if (j < ((volatile A *)a)->n) goto ibody;
next:
    i++;
ocond:
    if (i < n) goto obody;
    a->h4 = List_Count(a->head);
}
