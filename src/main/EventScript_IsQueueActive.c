#include "types.h"
extern u8 EventScript_GetQueueState(void);
s32 EventScript_IsQueueActive(void) { return EventScript_GetQueueState() != 0; }
