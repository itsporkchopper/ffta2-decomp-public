#include "types.h"

typedef struct { u16 f0; u16 pad; s32 chan; } GxDisplayState;

extern GxDisplayState gGxDisplayState;
extern u16 gGxSavedDisplayMode[];

void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d)
{
    u32 f = gGxDisplayState.f0;
    u32 displayControl = *(volatile u32 *)0x04000000;
    gGxSavedDisplayMode[0] = displayMode;
    if (f == 0) {
        displayMode = 0;
    }
    *(volatile u32 *)0x04000000 = bgMode | ((displayControl & 0xfff0fff0) | (displayMode << 16)) | (bg0Is3d << 3);
    if (gGxSavedDisplayMode[0] == 0) {
        gGxDisplayState.f0 = 0;
    }
}
