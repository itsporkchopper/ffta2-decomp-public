#include "types.h"
extern void UiObj_RequestDestroy(u32 p);
void EventMessage_RequestSegmentedTextPanelDestroy(u32 *o) { if (o[6] == 0) return; UiObj_RequestDestroy(o[6]); }
