#include "event_script_opcode.h"
extern s32 EventScript_DispatchValueQuery(u32 queryIndex, u16 firstArgument, u32 secondArgument, u32 thirdArgument);
extern void EventScript_SetResult(u32 scriptResult);
s32 EventScript_OpQueryUnaryValue(EventScriptContext *self, u8 *command) {
    EventScript_SetResult(EventScript_DispatchValueQuery(command[2], command[3] | (command[4] << 8), 0, 0));
    return 0x10;
}
