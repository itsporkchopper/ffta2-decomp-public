#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 type; u8 rowOffset; u16 itemCount; u16 visibleBaseIndex; u16 selectedIndex; u8 *payload; } MenuWidgetListSelectionRecord;
typedef struct { u8 recordCount; u8 pad; u16 buf[0x201]; MenuWidgetListSelectionRecord records[3]; } MenuWidgetListSelectionRecordsAccess;

extern void MenuWidget_RebuildAndSortContentLists(void *p, u16 *a);
extern void UiElements_ClearTextUploadMarks(void *p);
extern u8 gMenuWidgetListPresetVisibleRowCountBase[];

void MenuWidget_RefreshListSelectionRecords(u8 *window)
{
    u16 previousRowOffsets[3];
    u16 selectedValues[3];
    s32 recordIndex;
    s32 candidateVisibleBase;
    s32 visibleRowCount;
    MenuWidgetListSelectionRecord *record;
    MenuWidgetListSelectionRecordsAccess *recordsBeforeRefresh;
    MenuWidgetListSelectionRecordsAccess *recordsAfterRefresh;
    switch (window[0x84]) {
    case 0:
    case 4:
    case 5:
        recordIndex = 0;
        goto c1;
b1:
        record = &recordsBeforeRefresh->records[recordIndex];
        {
            u16 index = record->selectedIndex;
            u8 *payload = record->payload;
            u16 previousRowOffset = record->rowOffset;
            u16 selectedValue = payload[index];
            previousRowOffsets[recordIndex] = previousRowOffset;
            selectedValues[recordIndex] = selectedValue;
        }
        recordIndex++;
c1:
        recordsBeforeRefresh = *(MenuWidgetListSelectionRecordsAccess **)(window + 0xa8);
        if (recordIndex < recordsBeforeRefresh->recordCount) goto b1;
        break;
    case 1:
    case 2:
        recordIndex = 0;
        goto c2;
b2:
        record = &recordsBeforeRefresh->records[recordIndex];
        {
            u16 index = record->selectedIndex;
            u16 *payload = (u16 *)record->payload;
            u16 previousRowOffset = record->rowOffset;
            u16 selectedValue = payload[index];
            previousRowOffsets[recordIndex] = previousRowOffset;
            selectedValues[recordIndex] = selectedValue;
        }
        recordIndex++;
c2:
        recordsBeforeRefresh = *(MenuWidgetListSelectionRecordsAccess **)(window + 0xa8);
        if (recordIndex < recordsBeforeRefresh->recordCount) goto b2;
        break;
    }
    MenuWidget_RebuildAndSortContentLists(window, selectedValues);
    recordIndex = 0;
    goto c3;
b3:
    record = &recordsAfterRefresh->records[recordIndex];
    candidateVisibleBase = record->selectedIndex - previousRowOffsets[recordIndex];
    visibleRowCount = gMenuWidgetListPresetVisibleRowCountBase[window[0x84] * 10];
    if (candidateVisibleBase < 0 || record->itemCount <= visibleRowCount) {
        record->visibleBaseIndex = 0;
    } else if (candidateVisibleBase + visibleRowCount >= record->itemCount) {
        record->visibleBaseIndex = record->itemCount - visibleRowCount;
    } else {
        record->visibleBaseIndex = candidateVisibleBase;
    }
    record->rowOffset = record->selectedIndex - record->visibleBaseIndex;
    recordIndex++;
c3:
    recordsAfterRefresh = *(MenuWidgetListSelectionRecordsAccess **)(window + 0xa8);
    if (recordIndex < recordsAfterRefresh->recordCount) goto b3;
    {
        u8 *t = *(u8 **)(window + 0xb4);
        if (t != 0) {
            u8 *t2 = *(u8 **)(t + 0x1d8);
            if (t2 != 0) {
                u8 *t3 = *(u8 **)(t2 + 0x7c);
                if (t3 != 0) {
                    UiElements_ClearTextUploadMarks(t3 + 0x24);
                }
            }
        }
    }
}
