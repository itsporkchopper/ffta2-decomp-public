#include "types.h"
extern void EventScript_CreateUnitEntranceTask(void);
s32 func_0209f154(u8 *self, u8 *cmd) {
    EventScript_CreateUnitEntranceTask();
    return 0x13;
}
