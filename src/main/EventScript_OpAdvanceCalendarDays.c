#include "event_script_opcode.h"
extern void SaveData_AdvanceCalendarDays(s32 a);
s32 EventScript_OpAdvanceCalendarDays(EventScriptContext *self, u8 *cmd) {
    SaveData_AdvanceCalendarDays(cmd[2]);
    return 0x10;
}
