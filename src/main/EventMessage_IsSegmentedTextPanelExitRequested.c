#include "event_message_task.h"
#include "types.h"
u32 EventMessage_IsSegmentedTextPanelExitRequested(void) { return gEventMessageTaskState.segmentedTextPanelExitRequested; }
