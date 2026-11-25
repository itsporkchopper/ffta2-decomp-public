#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_ClampScrollOffsetToCursorX(void);
void WorldMap_ClampScrollOffsetToCursor(void){ u8 *s; s32 *pd; s32 *pa; s32 a; s32 d; WorldMap_ClampScrollOffsetToCursorX(); s = gWorldMap; pa = (s32 *)(*(u8 **)(s + 0x1bc) + 8); pd = (s32 *)(s + 0xf0); d = *pd; a = *pa; d = a - d;
    if (d < 0x30000) {
        *pd = a - 0x30000;
        return;
    }
    if (d > 0x64000) {
        *pd = a - 0x64000;
    }
}
