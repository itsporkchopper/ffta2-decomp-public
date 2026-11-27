#include "types.h"
extern void EventScript_GetSceneResourceEntryId(void);
extern void func_020f59b4(void);
s32 func_0209f6cc(u8 *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        EventScript_GetSceneResourceEntryId();
    }
    func_020f59b4();
    return 0x10;
}
