#include "types.h"
extern void func_02093bb8(void);
extern void EventScript_SetPendingSceneResourceEntryId(void);
s32 func_0209f5ec(u8 *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        func_02093bb8();
    }
    EventScript_SetPendingSceneResourceEntryId();
    return 0x10;
}
