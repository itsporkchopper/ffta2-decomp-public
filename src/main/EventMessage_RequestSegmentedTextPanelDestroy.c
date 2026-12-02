#include "types.h"
extern void UiObj_RequestDestroy(u32 object);
void EventMessage_RequestSegmentedTextPanelDestroy(u32 *panelContext) { if (panelContext[6] == 0) return; UiObj_RequestDestroy(panelContext[6]); }
