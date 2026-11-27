#include "types.h"
extern void EventScript_CreateCustomArgumentMessageWindowTask(void);
s32 EventScript_OpCreateCustomArgumentMessageWindowTask(void) {
    EventScript_CreateCustomArgumentMessageWindowTask();
    return 0x13;
}
