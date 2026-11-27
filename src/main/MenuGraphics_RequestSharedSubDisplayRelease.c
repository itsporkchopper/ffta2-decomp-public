#include "types.h"
extern struct { u32 pad[3]; u32 fc; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern void MenuGraphics_ReleaseSharedSubResources(void);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
void MenuGraphics_RequestSharedSubDisplayRelease(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.fc = 0;
    MenuGraphics_ReleaseSharedSubResources();
    MenuGraphics_ReleaseStateWhenReadsComplete();
}
