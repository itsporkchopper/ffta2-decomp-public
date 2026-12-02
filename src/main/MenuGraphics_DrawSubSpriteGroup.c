#include "menu_graphics_resource.h"
#include "sub_oam.h"
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_DrawSubSpriteGroup(MenuGraphicsSpriteList *spriteGroup, s16 x, s16 y, s8 affineIndex, u8 priority, s8 paletteOverride)
{
    u32 i;
    SubOamEntry oamEntry;
    OamSpritePart *sprite;
    u32 shapeAndSize;
    u32 paletteIndex;
    s32 oamX;
    s32 oamY;
    u32 transformFlags;
    u32 baseAttribute2;
    i = 0;
    goto cond;
body:
    sprite = &spriteGroup->sprites[i];
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    paletteIndex = sprite->paletteIndex;
    if (*(s8 *)&paletteOverride != -1) paletteIndex = *(s8 *)&paletteOverride;
    if (affineIndex != -1) {
        oamX = (s16)((u32)(s32)sprite->x + (u32)x);
        oamY = (s16)((u32)(s32)sprite->y + (u32)y);
        if (oamY > 0x100) goto next;
        { u32 packedXBits = ((u32)oamX << 23) >> 7; u32 attributes01Bits = (oamY & 0xff) | ((u32)affineIndex << 25) | shapeAndSize | packedXBits; u16 h2 = sprite->baseAttribute2; oamEntry.packedAttributes01 = attributes01Bits | 0x100; oamEntry.attribute2 = h2 | (*(u8 *)&priority << 10) | (paletteIndex << 12); }
    } else {
        transformFlags = Oam_PackTransformFlags(sprite->affineEnabled, sprite->horizontalFlip, sprite->verticalFlip, sprite->doubleSizeOrDisable);
        oamX = (s16)((u32)(s32)sprite->x + (u32)x);
        oamY = (s16)((u32)(s32)sprite->y + (u32)y);
        if (oamY > 0x100) goto next;
        baseAttribute2 = sprite->baseAttribute2;
        if (transformFlags == 0x100 || transformFlags == 0x300) {
            oamEntry.packedAttributes01 = transformFlags | (shapeAndSize | ((oamY & 0xff) | 0x8000000) | (((u32)oamX << 23) >> 7));
        } else {
            oamEntry.packedAttributes01 = transformFlags | (shapeAndSize | (oamY & 0xff) | (((u32)oamX << 23) >> 7));
        }
        oamEntry.attribute2 = baseAttribute2 | (*(u8 *)&priority << 10) | (paletteIndex << 12);
    }
    MenuGraphics_AppendSubOamEntry(&oamEntry);
next:
    i++;
cond:
    if (i < spriteGroup->spriteCount) goto body;
}
