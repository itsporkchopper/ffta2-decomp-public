#include "types.h"
extern s32 func_0209c6b0(void);
extern void EventScript_StartInputFadeOutTask(void);
s32 EventScript_OpStartOrRequestInputFadeOutTaskExit(u8 *self, u8 *cmd) {
    if (cmd[2] != 0) {
        if (func_0209c6b0() != 0) return 0x10;
        *(void **)(self + 0x1c) = (void *)func_0209c6b0;
        return 0x15;
    }
    EventScript_StartInputFadeOutTask();
    return 0x10;
}
