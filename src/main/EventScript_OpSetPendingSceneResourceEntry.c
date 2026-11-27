#include "types.h"
extern void EventScript_GetSceneResourceEntryId(void);
extern void EventScript_SetPendingSceneResourceEntryId(void);
s32 EventScript_OpSetPendingSceneResourceEntry(u8 *self, u8 *cmd) {
    if ((u16)(cmd[2] | (cmd[3] << 8)) == 0) {
        EventScript_GetSceneResourceEntryId();
    }
    EventScript_SetPendingSceneResourceEntryId();
    return 0x10;
}
