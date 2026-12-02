#include "menu_widget_kinds.h"

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuWidget_ApplyListSelectionState(MenuWidgetListSelectionHost *window)
{
    s32 recordIndex;
    s32 stateIndex;
    u16 valueIndex;
    MenuWidgetListSelectionWorkspace *recordsForSelection;
    MenuWidgetListSelectionWorkspace *recordsForUpdate;
    MenuWidgetListSelectionRecord *record;
    MenuWidgetListSelectionSnapshotRow *selectionState;
    window->selectionWorkspace->selectedRecordIndex = window->restoredSelection.selectedRecordIndex;
    if (window->selectionWorkspace->selectedRecordIndex >= window->selectionWorkspace->recordCount) {
        window->selectionWorkspace->selectedRecordIndex = window->selectionWorkspace->recordCount - 1;
    }
    recordIndex = 0;
    goto c1;
b1:
    if (window->restoredSelection.selectedContentSelector == recordsForSelection->records[recordIndex].contentSelector) {
        recordsForSelection->selectedRecordIndex = recordIndex;
        goto d1;
    }
    recordIndex++;
c1:
    recordsForSelection = window->selectionWorkspace;
    if (recordIndex < recordsForSelection->recordCount) goto b1;
d1:
    recordIndex = 0;
    goto c2;
b2:
    record = &recordsForUpdate->records[recordIndex];
    stateIndex = 0;
    goto c3;
b3:
    selectionState = &window->restoredSelection.rows[stateIndex];
    if (record->contentSelector == selectionState->contentSelector) {
        record->firstVisibleIndex = selectionState->firstVisibleIndex;
        record->selectionRowOffset = selectionState->selectionRowOffset;
        record->selectedIndex = selectionState->firstVisibleIndex + selectionState->selectionRowOffset;
        if (record->selectedIndex >= record->valueCount) {
            record->selectedIndex = record->valueCount - 1;
        }
        if (selectionState->selectedValue != 0) {
            valueIndex = 0;
            goto c4;
b4:
            {
                u32 candidateValue = 0;
                switch (window->presetIndex) {
                case 0:
                case 4:
                case 5:
                    candidateValue = ((u8 *)record->values)[valueIndex];
                    break;
                case 1:
                case 2:
                case 3:
                    candidateValue = ((u16 *)record->values)[valueIndex];
                    break;
                }
                if (candidateValue == selectionState->selectedValue) {
                    record->selectedIndex = valueIndex;
                    record->selectionRowOffset = 0xff;
                    goto d4;
                }
            }
            valueIndex++;
c4:
            if (valueIndex < record->valueCount) goto b4;
d4:;
        }
    }
    stateIndex++;
c3:
    if (stateIndex < window->restoredSelection.recordCount) goto b3;
    recordIndex++;
c2:
    recordsForUpdate = window->selectionWorkspace;
    if (recordIndex < recordsForUpdate->recordCount) goto b2;
}
