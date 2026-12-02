#include "types.h"

extern s32 Scene_GetSubmode(void);

s32 MenuGraphics_ResolveSceneIndex(s32 sceneId)
{
    if (sceneId != 2) {
        return sceneId;
    }
    switch (Scene_GetSubmode()) {
    case 0: return 0xb;
    case 1: return 0xc;
    case 2: return 0xd;
    case 3: return 0xe;
    case 4: return 0xf;
    case 5: return 0x10;
    case 6: return 0x11;
    case 7: return 0x12;
    case 8: return 0x13;
    default: return 0;
    }
}
