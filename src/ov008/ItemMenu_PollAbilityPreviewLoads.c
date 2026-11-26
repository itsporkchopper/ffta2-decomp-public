#include "types.h"

extern u32 UiResource_AreLoadsComplete(void);

u32 ItemMenu_PollAbilityPreviewLoads(void)
{
    return UiResource_AreLoadsComplete();
}
