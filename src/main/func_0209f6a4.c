#include "types.h"
extern void MenuWidget_ClearMessageImageOrderAndFlagThunk(s32 a);
extern void MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(s32 a);
s32 func_0209f6a4(u8 *self, u8 *cmd) {
    if (cmd[3] != 0) {
        MenuWidget_ClearMessageImageOrderAndFlagThunk(cmd[2]);
    } else {
        MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(cmd[2]);
    }
    return 0x10;
}
