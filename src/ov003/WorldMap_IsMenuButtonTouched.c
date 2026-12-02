#include "world_map_state.h"

typedef struct WorldMapMenuButtonAccess { u8 pad[0x7c]; u8 hitRects[4]; } WorldMapMenuButtonAccess;
extern WorldMapState *gWorldMap;
extern int Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern int HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 c);

BOOL WorldMap_IsMenuButtonTouched(void)
{
    u8 touchX, touchY;
    WorldMapMenuButtonAccess *menuButton = (WorldMapMenuButtonAccess *)gWorldMap->menuButton;
    if (menuButton == 0) return 0;
    if (Touch_GetPos(&touchX, &touchY) != 0) {
        if (HitRects_FindAt((u8 *)menuButton + 0x7c, touchX, touchY, 4) >= 0) return 1;
    }
    return 0;
}
