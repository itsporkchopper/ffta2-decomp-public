#include "types.h"
extern struct { u32 pad[5]; u32 f14; } data_02130174;
extern struct { u32 pad[3]; u32 fc; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern s32 Obj_GetTileTextSubBgLayer(u32);
s32 MenuGraphics_GetSubDisplayMessageTransitionState(void)
{
    switch (data_02130174.f14) {
    case 0:
        return 0;
    case 1:
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.fc) == 1) {
            return 2;
        }
        return 1;
    default:
        return 2;
    }
}
