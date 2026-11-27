#include "types.h"
extern void SaveData_AdvanceCalendarDays(s32 a);
s32 EventScript_OpAdvanceCalendarDays(u8 *self, u8 *cmd) {
    SaveData_AdvanceCalendarDays(cmd[2]);
    return 0x10;
}
