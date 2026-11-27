#include "types.h"

typedef struct { void *head; u16 h4; s16 n; } A;

extern s32 Ability_AllowsAiReferenceAbilityComparison(s32);
extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

#pragma opt_strength_reduction off
void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(A *a)
{
    s32 i = 0;
    s32 o;
    goto cond;
body:
    o = i * 0x1c;
    if (Ability_AllowsAiReferenceAbilityComparison(*(u16 *)((u8 *)a + o + 0x18)) != 0 && *((u8 *)a + o + 0x21) == 0) {
        a->head = List_Prepend(a->head, (u8 *)a + 8 + o);
    }
    i++;
cond:
    if (i < ((volatile A *)a)->n) goto body;
    a->h4 = List_Count(a->head);
}
#pragma opt_strength_reduction reset
