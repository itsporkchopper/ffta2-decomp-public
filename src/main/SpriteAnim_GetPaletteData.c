#include "sprite_resource.h"

extern u8 *List_FindByKey(u32 listHead, u32 key);
extern u32 SpriteAnim_GetPaletteSize(u32 paletteSizeCode);

typedef struct {
    u8 pad[0x10];
    u8 *animationData;
    u8 pad2[0x1c - 0x14];
    u16 resourceId;
} SpriteAnimPaletteQueryResourcePrefixView;


u32 SpriteAnim_GetPaletteData(SpriteAnimManager *manager, SpriteAnimation *animation, u32 *paletteDataOut)
{
    u8 *paletteEntry;
    u32 paletteByteSize;
    if (animation->layers[0].animationEntry == 0) return 0;
    if (animation->layers[0].currentCommand == 0) return 0;
    paletteEntry = List_FindByKey((u32)manager->resourceCache->paletteEntries, ((SpriteAnimPaletteQueryResourcePrefixView *)animation->layers[0].animationEntry)->resourceId);
    paletteByteSize = SpriteAnim_GetPaletteSize(((SpriteAnimPaletteQueryResourcePrefixView *)animation->layers[0].animationEntry)->animationData[3]);
    *paletteDataOut = *(u32 *)(paletteEntry + 0x10) + animation->layers[0].currentCommand[1] * 16 + animation->layers[0].paletteIndexOffset * paletteByteSize;
    return SpriteAnim_GetPaletteSize(((SpriteAnimPaletteQueryResourcePrefixView *)animation->layers[0].animationEntry)->animationData[3]);
}
