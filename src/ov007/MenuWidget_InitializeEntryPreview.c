#include "entry_data.h"
#include "menu_widget_kinds.h"
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u8 MenuWidget_GetEntryMessageOffset(u32 entryId);
extern u32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 entryId);
extern void MenuWidget_ReadEntryPreviewSummaryByte(u32 entryId, u8 *summaryOut);
extern u8 UnitList_CollectUnits(u32 mode, u32 selectionArgument, u32 *out, u32 max);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);

void MenuWidget_InitializeEntryPreview(MenuWidgetContentPreviewEntry *preview, u16 entryId)
{
    struct { u8 lo : 3; u8 m : 2; u8 hi : 3; } evaluationSummary;
    u32 propertyBitSet;
    s32 unitIndex;
    if (entryId == 0) return;
    MI_CpuFill8(preview, 0, 0x20);
    preview->entryId = entryId;
    preview->messageOffset = MenuWidget_GetEntryMessageOffset(entryId);
    preview->indicatorCount = SystemData_GetMenuEntryDefinition(entryId)->indicatorCount;
    if (MenuWidget_IsEntryInStatesSevenEightOrTwelve(entryId) == 0) return;
    MenuWidget_ReadEntryPreviewSummaryByte(entryId, (u8 *)&evaluationSummary);
    preview->animationVariant = evaluationSummary.m;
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
