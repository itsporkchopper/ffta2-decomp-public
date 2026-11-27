#include "types.h"
extern void UnitRoster_RemoveUnitToBackup(s32 a);
s32 func_0209f37c(u8 *self, u8 *cmd) {
    UnitRoster_RemoveUnitToBackup(cmd[2]);
    return 0x10;
}
