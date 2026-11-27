#include "types.h"
extern struct { u32 pad[3]; u32 fc; u32 f10; u32 f14; u32 p[4]; u32 f28; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern s32 MenuGraphics_PrepareSubDisplayForMenu(s32);
extern void MenuGraphics_EnableAndLoadSharedSubResources(void);
s32 MenuGraphics_BeginSharedSubDisplaySetup(void)
{
    gMenuGraphicsSubDisplayTransitionOffsetX.f28 = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc != 0) return 1;
    if (MenuGraphics_PrepareSubDisplayForMenu(0) == 0) return 0;
    gMenuGraphicsSubDisplayTransitionOffsetX.f14 = 0xd;
    MenuGraphics_EnableAndLoadSharedSubResources();
    return 1;
}
