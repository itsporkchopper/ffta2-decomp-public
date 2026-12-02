#include "event_message_task.h"
#include "types.h"
BOOL EventMessage_IsUnitMessageTaskAbsent(void) { return gEventMessageTaskState.unitMessageTask == 0; }
