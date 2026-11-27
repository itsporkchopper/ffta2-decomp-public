#include "types.h"
typedef struct {
    u16 id;
    u8 messageOffset, indicatorCount, unitCount, b5;
    u16 pad6;
    u32 units[1];
} MenuWidgetEntryPreviewAccess;
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 MenuWidget_GetEntryMessageOffset(u32 a);
extern u8 *SystemData_GetMenuEntryDefinition(u32 a);
extern u32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 a);
extern void MenuWidget_ReadEntryPreviewSummaryByte(u32 a, u8 *b);
extern u8 UnitList_CollectUnits(u32 a, u32 b, u32 *c, u32 d);
extern u32 Unit_GetProperty(u32 a, u32 b);

void MenuWidget_InitializeEntryPreview(MenuWidgetEntryPreviewAccess *preview, u16 entryId)
{
    struct { u8 lo : 3; u8 m : 2; u8 hi : 3; } st;
    u32 propertyBitSet;
    s32 unitIndex;
    if (entryId == 0) return;
    MI_CpuFill8(preview, 0, 0x20);
    preview->id = entryId;
    preview->messageOffset = MenuWidget_GetEntryMessageOffset(entryId);
    preview->indicatorCount = SystemData_GetMenuEntryDefinition(entryId)[0x29];
    if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(entryId) == 0) return;
    MenuWidget_ReadEntryPreviewSummaryByte(entryId, (u8 *)&st);
    preview->b5 = st.m;
    preview->unitCount = UnitList_CollectUnits(1, entryId, preview->units, 6);
    unitIndex = 0;
    goto cond;
body:
    propertyBitSet = (Unit_GetProperty(preview->units[unitIndex], 8) & 2) ? 1 : 0;
    if (propertyBitSet != 0) {
        u32 swapUnit = preview->units[unitIndex];
        preview->units[unitIndex] = preview->units[0];
        preview->units[0] = swapUnit;
        return;
    }
    unitIndex++;
cond:
    if (unitIndex < preview->unitCount) goto body;
}
