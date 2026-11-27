#include "types.h"
extern void EventScript_CreateUnitPositionTask(void);
s32 EventScript_OpCreateUnitPositionTask(void) {
    EventScript_CreateUnitPositionTask();
    return 0x13;
}
