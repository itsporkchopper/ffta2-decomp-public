#include "event_script_opcode.h"
extern u32 EventScript_GetSelectionCount(void);
extern void EventScript_SetSelectionValue(u32 a, u32 b);
extern void EventScript_SetSelectionCount(u32 a);
s32 EventScript_OpAppendSelectionValues(EventScriptContext *self, u8 *command) {
    u32 r0 = EventScript_GetSelectionCount();
    u32 n = r0;
    if (n >= 0x18) return 0x10;
    if (command[2] != 0) {
        n = (n + 1) & 0xff;
        EventScript_SetSelectionValue(r0, command[2]);
    }
    if (command[3] != 0) {
        u32 c = n;
        n = (n + 1) & 0xff;
        EventScript_SetSelectionValue(c, command[3]);
    }
    EventScript_SetSelectionCount(n);
    return 0x10;
}
