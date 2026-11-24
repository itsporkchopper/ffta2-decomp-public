#include "types.h"

extern struct { u32 f0; u32 pad; u32 transitionState; } gItemInfoDetailPanel;

u32 ItemInfo_GetDetailTransitionState(void)
{
    return gItemInfoDetailPanel.transitionState;
}
