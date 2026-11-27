#include "types.h"

extern u8 *gWorldMapMiniRuntimeState;
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);

void WorldMapMini_ReleaseSubBg0Tilemap(s32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(gWorldMapMiniRuntimeState + 0x508, 0, a);
}
