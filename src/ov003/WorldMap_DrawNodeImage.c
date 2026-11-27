#include "types.h"

typedef struct { u8 pad[0xc]; s16 x; s16 y; } P;
typedef struct { u8 pad[0x36c + 0x8000]; u32 h; } G;
extern G *gWorldMap;
extern void UiTexture_DrawFullTexture(u32 h, s32 x, s32 y, u32 a, u32 b, u32 c, u32 d, u32 e);

void WorldMap_DrawNodeImage(u32 u0, u32 u1, u32 u2, u32 u3, P *p, u32 d)
{
    UiTexture_DrawFullTexture(gWorldMap->h, p->x, p->y, 0, 0, 1, 0x1f, d);
}
