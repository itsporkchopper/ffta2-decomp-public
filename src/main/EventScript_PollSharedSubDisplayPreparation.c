#include "types.h"

extern s32 MenuGraphics_PrepareSharedSubDisplayResources(void);

s32 EventScript_PollSharedSubDisplayPreparation(void)
{
    return MenuGraphics_PrepareSharedSubDisplayResources() != 0;
}
