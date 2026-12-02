#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 presetCode;
    u8 selectionOffset;
    volatile u16 valueCount;
    u16 visibleColumnBaseIndex;
    u16 selectedValueIndex;
    u16 *values;
} MenuWidgetPresetListSelectionRecord;
extern s32 MenuWidget_GetHalfwordContentSortKey(u32 entryId, u32 presetCode, u32 sortMode);

#pragma opt_strength_reduction off
void MenuWidget_SortHalfwordContentList(MenuWidgetPresetListSelectionRecord *selectionRecord, u32 sortMode, u32 selectedValue)
{
    s32 sortKey;
    s32 n;
    s32 j;
    u16 *values;
    s32 zero;
    if (selectionRecord == 0) {
        return;
    }
    if (sortMode >= 7) {
        return;
    }
    if (sortMode == 0) {
        return;
    }
    values = selectionRecord->values;
    zero = 0;
    n = selectionRecord->valueCount - 1;
    goto ocond;
obody:
    j = zero;
    goto icond;
ibody:
    sortKey = MenuWidget_GetHalfwordContentSortKey(values[j], selectionRecord->presetCode, sortMode);
    if (sortKey > MenuWidget_GetHalfwordContentSortKey(values[j + 1], selectionRecord->presetCode, sortMode)) {
        u16 t = values[j];
        values[j] = values[j + 1];
        values[j + 1] = t;
    }
    j++;
icond:
    if (j < n) goto ibody;
    n--;
ocond:
    if (n >= 0) goto obody;
    n = 0;
    selectionRecord->selectedValueIndex = n;
    if (selectedValue == 0xffff) {
        return;
    }
    goto fcond;
fbody:
    if (selectedValue == values[n]) {
        selectionRecord->selectedValueIndex = n;
        return;
    }
    n++;
fcond:
    if (n < selectionRecord->valueCount) goto fbody;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
