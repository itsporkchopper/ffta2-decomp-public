#include "types.h"

typedef struct WorldMapMenuButtonAccess { u8 pad[0x7c]; u8 f7c[4]; } WorldMapMenuButtonAccess;
typedef struct WorldMapMenuButtonContextAccess { u8 pad[0x174]; WorldMapMenuButtonAccess *menuButton; } WorldMapMenuButtonContextAccess;
extern WorldMapMenuButtonContextAccess *gWorldMap;
extern int Touch_GetPos(u8 *a, u8 *b);
extern int HitRects_FindAt(void *p, u32 a, u32 b, u32 c);

BOOL WorldMap_IsMenuButtonTouched(void)
{
    u8 touchX, touchY;
    WorldMapMenuButtonAccess *menuButton = gWorldMap->menuButton;
    if (menuButton == 0) return 0;
    if (Touch_GetPos(&touchX, &touchY) != 0) {
        if (HitRects_FindAt((u8 *)menuButton + 0x7c, touchX, touchY, 4) >= 0) return 1;
    }
    return 0;
}
