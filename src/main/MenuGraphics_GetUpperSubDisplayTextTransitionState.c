#include "types.h"
extern struct { u32 pad[5]; u32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { u32 pad[2]; u32 f8; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern s32 Obj_GetTileTextSubBgLayer(u32);
s32 MenuGraphics_GetUpperSubDisplayTextTransitionState(void)
{
    switch (gMenuGraphicsSubDisplayTransitionOffsetX.f14) {
    case 0:
    case 1:
        return 0;
    case 2:
    case 3:
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.f8) == 1) {
            return 2;
        }
        return 1;
    default:
        return 2;
    }
}
