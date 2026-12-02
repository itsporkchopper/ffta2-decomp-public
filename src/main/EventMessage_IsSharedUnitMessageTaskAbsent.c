#include "event_message_task.h"
#include "types.h"
BOOL EventMessage_IsSharedUnitMessageTaskAbsent(void) { return gEventMessageTaskState.unitMessageTask == 0; }
