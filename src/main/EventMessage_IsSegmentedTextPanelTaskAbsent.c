#include "event_message_task.h"
#include "types.h"
BOOL EventMessage_IsSegmentedTextPanelTaskAbsent(void) { return gEventMessageTaskState.segmentedPanelTask == 0; }
