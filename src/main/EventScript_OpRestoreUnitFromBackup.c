#include "types.h"
extern void UnitRoster_RestoreUnitFromBackup(void);
s32 EventScript_OpRestoreUnitFromBackup(u8 *self, u8 *cmd) {
    UnitRoster_RestoreUnitFromBackup();
    return 0x10;
}
