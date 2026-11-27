#include "types.h"

extern s32 PartyMenu_CompareAbilityGroupRows(void *, void *);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32 (*)(void *, void *));

void PartyMenu_SortAbilityGroupRows(void *base, s32 n) {
    u32 stk[27];
    Array_SortRecordsWithWorkspace(stk, base, 0xc, n, PartyMenu_CompareAbilityGroupRows);
}
