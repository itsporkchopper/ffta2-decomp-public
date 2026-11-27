#include "types.h"

extern s32 PartyMenu_CompareUnitTypeRows(void *, void *);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32 (*)(void *, void *));

void PartyMenu_SortUnitTypeRows(u8 *self, s32 n) {
    u32 stk[28];
    Array_SortRecordsWithWorkspace(stk, *(void **)(self + 0x218), 0x10, n, PartyMenu_CompareUnitTypeRows);
}
