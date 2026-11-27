#include "types.h"
extern s32 MenuGraphics_PrepareSubDisplayForMenu(s32);
extern void MenuGraphics_EnableAndLoadSharedSubResources(void);
s32 MenuGraphics_PrepareSharedSubDisplayResources(void)
{
    if (MenuGraphics_PrepareSubDisplayForMenu(0) == 0) return 0;
    MenuGraphics_EnableAndLoadSharedSubResources();
    return 1;
}
