#include "types.h"

typedef struct G { u8 pad[0x254]; u32 arr[32]; } G;
extern G *gWorldMap;
extern void WorldMap_ReleaseEffectSlot(u32 p);

void WorldMap_ReleaseListedEffects(void)
{
    s32 i = 0;
    u32 z = 0;
    goto cond;
body:
    WorldMap_ReleaseEffectSlot(gWorldMap->arr[i]);
    gWorldMap->arr[i] = z;
    i++;
cond:
    if (i < *(s32 *)((u8 *)gWorldMap + 0x2d4)) goto body;
    *(s32 *)((u8 *)gWorldMap + 0x2d4) = 0;
}
