#include "types.h"

typedef struct MenuWidgetListRecordStorage {
    u8 presetIndex;
    u8 selectionOffset;
    u16 valueCount;
    u16 visibleColumnBaseIndex;
    u16 selectedValueIndex;
    void *values;
} MenuWidgetListRecordStorage;
typedef struct MenuWidgetListRecordsAccess {
    u8 recordCount;
    u8 selectedRecordIndex;
    u8 pad[0x402];
    MenuWidgetListRecordStorage records[1];
} MenuWidgetListRecordsAccess;
typedef struct MenuWidgetListSelectionState {
    u16 presetIndex;
    u16 visibleColumnBaseIndex;
    u16 preferredValue;
    u16 selectionOffset;
} MenuWidgetListSelectionState;
typedef struct MenuWidgetSelectionStateAccess {
    u8 pad0[0x84];
    u8 mode;
    u8 pad1[5];
    u16 preferredPresetIndex;
    u16 initialRecordIndex;
    u16 selectionStateCount;
    MenuWidgetListSelectionState selectionStates[1];
    u8 pad2[0xa8 - 0x98];
    MenuWidgetListRecordsAccess *recordStorage;
} MenuWidgetSelectionStateAccess;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuWidget_ApplyListSelectionState(MenuWidgetSelectionStateAccess *window)
{
    s32 recordIndex;
    s32 stateIndex;
    u16 valueIndex;
    MenuWidgetListRecordsAccess *recordsForSelection;
    MenuWidgetListRecordsAccess *recordsForUpdate;
    MenuWidgetListRecordStorage *record;
    MenuWidgetListSelectionState *selectionState;
    window->recordStorage->selectedRecordIndex = window->initialRecordIndex;
    if (window->recordStorage->selectedRecordIndex >= window->recordStorage->recordCount) {
        window->recordStorage->selectedRecordIndex = window->recordStorage->recordCount - 1;
    }
    recordIndex = 0;
    goto c1;
b1:
    if (window->preferredPresetIndex == recordsForSelection->records[recordIndex].presetIndex) {
        recordsForSelection->selectedRecordIndex = recordIndex;
        goto d1;
    }
    recordIndex++;
c1:
    recordsForSelection = window->recordStorage;
    if (recordIndex < recordsForSelection->recordCount) goto b1;
d1:
    recordIndex = 0;
    goto c2;
b2:
    record = &recordsForUpdate->records[recordIndex];
    stateIndex = 0;
    goto c3;
b3:
    selectionState = &window->selectionStates[stateIndex];
    if (record->presetIndex == selectionState->presetIndex) {
        record->visibleColumnBaseIndex = selectionState->visibleColumnBaseIndex;
        record->selectionOffset = selectionState->selectionOffset;
        record->selectedValueIndex = selectionState->visibleColumnBaseIndex + selectionState->selectionOffset;
        if (record->selectedValueIndex >= record->valueCount) {
            record->selectedValueIndex = record->valueCount - 1;
        }
        if (selectionState->preferredValue != 0) {
            valueIndex = 0;
            goto c4;
b4:
            {
                u32 candidateValue = 0;
                switch (window->mode) {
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
                if (candidateValue == selectionState->preferredValue) {
                    record->selectedValueIndex = valueIndex;
                    record->selectionOffset = 0xff;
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
    if (stateIndex < window->selectionStateCount) goto b3;
    recordIndex++;
c2:
    recordsForUpdate = window->recordStorage;
    if (recordIndex < recordsForUpdate->recordCount) goto b2;
}
