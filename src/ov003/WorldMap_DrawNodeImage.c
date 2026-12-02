#include "world_map_state.h"

typedef struct { u8 pad[0xc]; s16 x; s16 y; } P;
extern WorldMapState *gWorldMap;
extern void UiTexture_DrawFullTexture(u32 texture, s32 x, s32 y, u32 depthValue, u32 paletteSlotIndex, u32 polygonId, u32 polygonAlpha, u32 drawContext);

void WorldMap_DrawNodeImage(u32 u0, u32 u1, u32 u2, u32 u3, P *p, u32 d)
{
    UiTexture_DrawFullTexture(gWorldMap->nodeGraTexture, p->x, p->y, 0, 0, 1, 0x1f, d);
}
