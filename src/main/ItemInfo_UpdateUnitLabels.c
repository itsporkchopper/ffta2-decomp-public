#include "types.h"

extern struct { u8 pad0[0x14]; u32 selectedUnit; u8 pad1[0x7c]; u16 firstLabelMessageId; u16 cachedTextValue; } gItemInfoState;
extern struct { s16 firstLabelX, firstLabelY, secondLabelX, secondLabelY; } gItemInfoViewLayoutPrefix;
extern u8 gItemInfoFirstUnitLabelObjectId[];
extern u8 gItemInfoSecondUnitLabelObjectId[];
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void MenuText_UpdateCachedMessage(void *p, s32 v, s32 a, s32 b, s32 c, s32 d, s32 e);

void ItemInfo_UpdateUnitLabels(void)
{
    u16 messageId = Unit_GetProperty(gItemInfoState.selectedUnit, 9);
    if (gItemInfoState.firstLabelMessageId != messageId) {
        gItemInfoState.firstLabelMessageId = messageId;
        MenuText_UpdateCachedMessage(gItemInfoFirstUnitLabelObjectId, messageId, gItemInfoViewLayoutPrefix.firstLabelX, gItemInfoViewLayoutPrefix.firstLabelY, 1, 0, 0);
    }
    messageId = Unit_GetProperty(gItemInfoState.selectedUnit, 0xc);
    if (gItemInfoState.cachedTextValue != messageId) {
        gItemInfoState.cachedTextValue = messageId;
        MenuText_UpdateCachedMessage(gItemInfoSecondUnitLabelObjectId, messageId, gItemInfoViewLayoutPrefix.secondLabelX, gItemInfoViewLayoutPrefix.secondLabelY, 1, 0, 0);
    }
}
