#include "types.h"
extern void EventScript_CreateMessageWindowTask(void);
s32 EventScript_OpCreateMessageWindowTask(void) { EventScript_CreateMessageWindowTask(); return 0x13; }
