#include "types.h"
extern struct { u16 h0; u16 h2; u8 b4 : 1; } gMenuGraphicsSubDisplaySetupStateStorage;
s32 MenuGraphics_IsSubDisplaySetupTaskComplete(void)
{
    if (gMenuGraphicsSubDisplaySetupStateStorage.b4 == 1) return 1;
    return 0;
}
