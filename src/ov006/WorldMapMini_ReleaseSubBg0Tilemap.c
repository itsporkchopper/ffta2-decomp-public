#include "types.h"

extern u8 *data_ov006_02136200;
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);

void WorldMapMini_ReleaseSubBg0Tilemap(s32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(data_ov006_02136200 + 0x508, 0, a);
}
