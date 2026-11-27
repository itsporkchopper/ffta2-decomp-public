#include "types.h"
extern struct { u32 pad[3]; u32 fc; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_BeginSharedSubResourceLoads(void);
void MenuGraphics_EnableAndLoadSharedSubResources(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.fc = 1;
    MenuGraphics_BeginSharedSubResourceLoads();
}
