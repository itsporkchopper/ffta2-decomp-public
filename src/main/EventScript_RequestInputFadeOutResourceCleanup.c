#include "event_message_task.h"
#include "types.h"
void EventScript_RequestInputFadeOutResourceCleanup(void) { gEventMessageTaskState.resourceCleanupSuppressed = 0; }
