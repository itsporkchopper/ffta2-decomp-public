#include "types.h"
extern void UnitRoster_RestoreUnitFromBackup(void);
s32 func_0209f390(u8 *self, u8 *cmd) {
    UnitRoster_RestoreUnitFromBackup();
    return 0x10;
}
