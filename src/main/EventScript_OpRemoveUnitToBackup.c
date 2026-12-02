#include "event_script_opcode.h"
extern void UnitRoster_RemoveUnitToBackup(s32 templateId);
s32 EventScript_OpRemoveUnitToBackup(EventScriptContext *self, u8 *cmd) {
    UnitRoster_RemoveUnitToBackup(cmd[2]);
    return 0x10;
}
