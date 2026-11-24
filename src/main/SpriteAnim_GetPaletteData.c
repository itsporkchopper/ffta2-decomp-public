#include "types.h"

extern u8 *List_FindByKey(u32 a, u32 b);
extern u32 SpriteAnim_GetPaletteSize(u32 a);

typedef struct {
    u8 pad[0x10];
    u8 *animationData;
    u8 pad2[0x1c - 0x14];
    u16 resourceId;
} A;

typedef struct {
    u8 pad[0x30];
    A *animationResource;
    u8 pad2[4];
    u8 *currentCommand;
    u8 pad3[0x5b - 0x3c];
    u8 paletteOffset;
} O;

typedef struct {
    u8 pad[0x5fa0];
    u8 *resourceCache;
} G;

u32 SpriteAnim_GetPaletteData(G *manager, O *anim, u32 *paletteDataOut)
{
    u8 *paletteEntry;
    u32 paletteByteSize;
    if (anim->animationResource == 0) return 0;
    if (anim->currentCommand == 0) return 0;
    paletteEntry = List_FindByKey(*(u32 *)(manager->resourceCache + 0x3dcc), anim->animationResource->resourceId);
    paletteByteSize = SpriteAnim_GetPaletteSize(anim->animationResource->animationData[3]);
    *paletteDataOut = *(u32 *)(paletteEntry + 0x10) + anim->currentCommand[1] * 16 + anim->paletteOffset * paletteByteSize;
    return SpriteAnim_GetPaletteSize(anim->animationResource->animationData[3]);
}
