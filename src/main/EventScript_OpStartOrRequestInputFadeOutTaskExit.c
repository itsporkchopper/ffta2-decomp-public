#include "types.h"
extern s32 EventScript_TryRequestInputFadeOutTaskExit(void);
extern void EventScript_StartInputFadeOutTask(void);
s32 EventScript_OpStartOrRequestInputFadeOutTaskExit(u8 *self, u8 *cmd) {
    if (cmd[2] != 0) {
        if (EventScript_TryRequestInputFadeOutTaskExit() != 0) return 0x10;
        *(void **)(self + 0x1c) = (void *)EventScript_TryRequestInputFadeOutTaskExit;
        return 0x15;
    }
    EventScript_StartInputFadeOutTask();
    return 0x10;
}
