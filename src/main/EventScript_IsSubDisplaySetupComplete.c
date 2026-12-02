#include "types.h"

extern s32 MenuGraphics_IsSubDisplaySetupTaskComplete(void);

s32 EventScript_IsSubDisplaySetupComplete(void)
{
    return MenuGraphics_IsSubDisplaySetupTaskComplete();
}
