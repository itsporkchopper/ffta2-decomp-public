#include "types.h"

extern void MenuGraphics_IsSubDisplaySetupTaskComplete(void);

void EventScript_IsSubDisplaySetupComplete(void)
{
    MenuGraphics_IsSubDisplaySetupTaskComplete();
}
