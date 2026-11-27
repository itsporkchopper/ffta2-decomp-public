#include "types.h"
extern struct { u32 pad[3]; u32 fc; u32 f10; u32 f14; u32 p[4]; u32 f28; } data_02130174;
extern s32 MenuGraphics_PrepareSubDisplayForMenu(s32);
extern void MenuGraphics_EnableAndLoadSharedSubResources(void);
s32 MenuGraphics_BeginSharedSubDisplaySetup(void)
{
    data_02130174.f28 = 1;
    if (data_02130174.fc != 0) return 1;
    if (MenuGraphics_PrepareSubDisplayForMenu(0) == 0) return 0;
    data_02130174.f14 = 0xd;
    MenuGraphics_EnableAndLoadSharedSubResources();
    return 1;
}
