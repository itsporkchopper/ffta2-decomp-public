#include "types.h"

typedef struct S174 { u8 pad[0x7c]; u8 f7c[4]; } S174;
typedef struct G { u8 pad[0x174]; S174 *p174; } G;
extern G *gWorldMap;
extern int Touch_GetPos(u8 *a, u8 *b);
extern int HitRects_FindAt(void *p, u32 a, u32 b, u32 c);

BOOL WorldMap_IsMenuButtonTouched(void)
{
    u8 a, b;
    S174 *p = gWorldMap->p174;
    if (p == 0) return 0;
    if (Touch_GetPos(&a, &b) != 0) {
        if (HitRects_FindAt((u8 *)p + 0x7c, a, b, 4) >= 0) return 1;
    }
    return 0;
}
