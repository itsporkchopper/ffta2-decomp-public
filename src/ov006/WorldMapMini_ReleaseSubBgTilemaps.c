#include "types.h"

extern u8 *data_ov006_02136200;
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);

void WorldMapMini_ReleaseSubBgTilemaps(s32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(data_ov006_02136200 + 0x490, 0, a);
    MenuGraphics_ReleaseSubBgTilemap(data_ov006_02136200 + 0x4b8, 2, a);
    MenuGraphics_ReleaseSubBgTilemap(data_ov006_02136200 + 0x4e0, 2, a);
    MenuGraphics_ReleaseSubBgTilemap(data_ov006_02136200 + 0x508, 0, a);
}
