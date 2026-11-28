#include "types.h"

extern u8 *List_FindByKey(u32 listHead, u32 key);
extern u32 SpriteAnim_GetPaletteSize(u32 paletteSizeCode);

typedef struct {
    u8 pad[0x10];
    u8 *animationData;
    u8 pad2[0x1c - 0x14];
    u16 resourceId;
} SpriteAnimPaletteQueryResourcePrefixView;

typedef struct {
    u8 pad[0x30];
    SpriteAnimPaletteQueryResourcePrefixView *animationResource;
    u8 pad2[4];
    u8 *currentCommand;
    u8 pad3[0x5b - 0x3c];
    u8 paletteOffset;
} SpriteAnimPaletteQueryAnimationPrefixView;

typedef struct {
    u8 pad[0x5fa0];
    u8 *resourceCache;
} SpriteAnimPaletteQueryManagerPrefixView;

u32 SpriteAnim_GetPaletteData(SpriteAnimPaletteQueryManagerPrefixView *manager, SpriteAnimPaletteQueryAnimationPrefixView *animation, u32 *paletteDataOut)
{
    u8 *paletteEntry;
    u32 paletteByteSize;
    if (animation->animationResource == 0) return 0;
    if (animation->currentCommand == 0) return 0;
    paletteEntry = List_FindByKey(*(u32 *)(manager->resourceCache + 0x3dcc), animation->animationResource->resourceId);
    paletteByteSize = SpriteAnim_GetPaletteSize(animation->animationResource->animationData[3]);
    *paletteDataOut = *(u32 *)(paletteEntry + 0x10) + animation->currentCommand[1] * 16 + animation->paletteOffset * paletteByteSize;
    return SpriteAnim_GetPaletteSize(animation->animationResource->animationData[3]);
}
