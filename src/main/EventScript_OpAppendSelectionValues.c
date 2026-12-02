#include "event_script_opcode.h"
extern u32 EventScript_GetSelectionCount(void);
extern void EventScript_SetSelectionValue(u32 selectionIndex, u32 selectionValue);
extern void EventScript_SetSelectionCount(u32 selectionCount);
s32 EventScript_OpAppendSelectionValues(EventScriptContext *self, u8 *command) {
    u32 initialSelectionCount = EventScript_GetSelectionCount();
    u32 selectionCount = initialSelectionCount;
    if (selectionCount >= 0x18) return 0x10;
    if (command[2] != 0) {
        selectionCount = (selectionCount + 1) & 0xff;
        EventScript_SetSelectionValue(initialSelectionCount, command[2]);
    }
    if (command[3] != 0) {
        u32 selectionIndex = selectionCount;
        selectionCount = (selectionCount + 1) & 0xff;
        EventScript_SetSelectionValue(selectionIndex, command[3]);
    }
    EventScript_SetSelectionCount(selectionCount);
    return 0x10;
}
