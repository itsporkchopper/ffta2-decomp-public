#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
#pragma opt_loop_invariants off
typedef struct N { struct N *next; u8 p[0xc]; u16 h; } N;
typedef struct { N *head; s16 h4; } L;
typedef struct { u32 pad : 24; u32 b24 : 1; u32 b25 : 1; u32 b26 : 1; } R;
typedef struct { u8 p[0x20]; R r; } Q;
typedef struct { u32 u; u8 p[6]; u16 ha; u8 pc[0x70]; u16 h7c; } O;
extern L *Battle_GetCurrentAiAbilityList(O *o);
extern void List_RemoveAllAndUpdateHead(L *l);
extern void Battle_PrependMatchingLoadoutAiAbilityEntries(u32 a, L *l, u32 b);
extern void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(L *l);
extern void Battle_PrependUnmarkedAiAbilityEntries(L *l);
extern void List_RemoveAndUpdateHead(L *l, N *n);
extern s32 Ability_PassesRestrictedAiAbilityFilter(u32 a);
extern s32 Ability_IsKindTen(u32 a);
extern Q *AbilityData_GetRecord(u32 a);
extern s16 List_Count(N *n);
s32 Battle_BuildFilteredAiAbilityList(O *o, u32 fl)
{
    u32 hi;
    u32 m;
    L *l;
    N *n;
    N *nx;
    hi = fl & ~0xff;
    m = fl & 0xff;
    l = Battle_GetCurrentAiAbilityList(o);
    List_RemoveAllAndUpdateHead(l);
    if (hi & 0x100) {
        Battle_PrependMatchingLoadoutAiAbilityEntries(o->u, l, o->h7c);
    } else if (hi & 0x400) {
        Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(l);
    } else {
        Battle_PrependUnmarkedAiAbilityEntries(l);
    }
    n = l->head;
    goto cond;
body:
    nx = n->next;
    if (o->ha & 0x10) {
        if (Ability_PassesRestrictedAiAbilityFilter(n->h) == 0) {
            List_RemoveAndUpdateHead(l, n);
            goto next;
        }
    }
    if ((hi & 0x200) == 0) {
        if (Ability_IsKindTen(n->h) != 0) {
            List_RemoveAndUpdateHead(l, n);
            goto next;
        }
    } else {
        if (Ability_IsKindTen(n->h) == 0) {
            List_RemoveAndUpdateHead(l, n);
            goto next;
        }
    }
    switch (m) {
    case 1:
        if (AbilityData_GetRecord(n->h)->r.b24 == 0) List_RemoveAndUpdateHead(l, n);
        break;
    case 2:
        if (n->h != 0x31f) List_RemoveAndUpdateHead(l, n);
        break;
    case 3:
        if (AbilityData_GetRecord(n->h)->r.b25 == 0) List_RemoveAndUpdateHead(l, n);
        break;
    case 4:
        if (AbilityData_GetRecord(n->h)->r.b26 == 0) List_RemoveAndUpdateHead(l, n);
        break;
    case 5:
        {
            Q *q = AbilityData_GetRecord(n->h);
            if (q->r.b26 == 0 && q->r.b25 == 0) List_RemoveAndUpdateHead(l, n);
        }
        break;
    }
next:
    n = nx;
cond:
    if (n != 0) goto body;
    l->h4 = List_Count(l->head);
    return l->h4;
}
