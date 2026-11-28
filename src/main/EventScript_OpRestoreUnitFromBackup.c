#include "event_script_opcode.h"
extern void UnitRoster_RestoreUnitFromBackup(void);
s32 EventScript_OpRestoreUnitFromBackup(EventScriptContext *self, u8 *cmd) {
    UnitRoster_RestoreUnitFromBackup();
    return 0x10;
}
