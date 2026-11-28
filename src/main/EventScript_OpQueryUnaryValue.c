#include "event_script_opcode.h"
extern void EventScript_DispatchValueQuery(u32 a, u16 b, u32 c, u32 d);
extern void EventScript_SetResult(void);
s32 EventScript_OpQueryUnaryValue(EventScriptContext *self, u8 *command) {
    EventScript_DispatchValueQuery(command[2], command[3] | (command[4] << 8), 0, 0);
    EventScript_SetResult();
    return 0x10;
}
