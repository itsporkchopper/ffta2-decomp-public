#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct {
    u8 presetCode;
    u8 selectionOffset;
    volatile u16 valueCount;
    u16 visibleColumnBaseIndex;
    u16 selectedValueIndex;
    u8 *values;
} MenuWidgetPresetListSelectionRecord;
extern s32 MenuWidget_GetByteContentSortKey(u32 contentId, u32 presetCode, u32 sortMode);

void MenuWidget_SortByteContentList(MenuWidgetPresetListSelectionRecord *selectionRecord, u32 sortMode, u16 selectedValue)
{
    s32 sortKey;
    s32 zero;
    s32 n;
    s32 j;
    u8 *values;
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
    sortKey = MenuWidget_GetByteContentSortKey(values[j], selectionRecord->presetCode, sortMode);
    if (sortKey > MenuWidget_GetByteContentSortKey((values + 1)[j], selectionRecord->presetCode, sortMode)) {
        u8 t = values[j];
        values[j] = (values + 1)[j];
        (values + 1)[j] = t;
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
    if ((u8)selectedValue == values[n]) {
        selectionRecord->selectedValueIndex = (u8)n;
        return;
    }
    n++;
fcond:
    if (n < selectionRecord->valueCount) goto fbody;
}
