#include "types.h"

extern struct { u8 pageIndex, pageCount; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 abilityCategory; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 textRedrawRequested; u32 f34; u32 f38; } gItemInfoState;

void ItemInfo_SetAbilityCategory(u32 abilityCategory)
{
    if (gItemInfoState.abilityCategory == abilityCategory) return;
    gItemInfoState.textRedrawRequested = 1;
    gItemInfoState.abilityCategory = abilityCategory;
    gItemInfoState.pageIndex = 0;
    gItemInfoState.pageCount = 0;
}
