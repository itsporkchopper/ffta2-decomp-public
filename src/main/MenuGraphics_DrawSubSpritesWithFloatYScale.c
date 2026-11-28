#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 shape; u8 size; u8 paletteIndex; u16 baseAttribute2; } MenuFloatScaleSpriteDescriptorView;
typedef struct { u8 spriteCount; u8 p[3]; MenuFloatScaleSpriteDescriptorView *sprites; } MenuFloatScaleSpriteGroupView;
typedef struct { u32 packedAttributes01; u16 attribute2; u16 pad; } MenuFloatScaleOamEntryView;
typedef struct { u8 p[0x1c0]; s32 secondarySpriteScaleFx12; } MenuFloatScaleStripPrefixView;
extern MenuFloatScaleStripPrefixView gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 Oam_PackShapeAndSize(u32 shape, u32 size);
extern s32 ObjShapeSize_GetWidth(u32 shapeAndSize);
extern s32 ObjShapeSize_GetHeight(u32 shapeAndSize);
extern void MenuGraphics_AppendSubOamEntry(MenuFloatScaleOamEntryView *oamEntry);
#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_DrawSubSpritesWithFloatYScale(MenuFloatScaleSpriteGroupView *spriteGroup, s16 x, s16 y, u8 affineIndex)
{
    u32 shapeAndSize;
    u32 spriteByteOffset;
    MenuFloatScaleSpriteDescriptorView *sprites;
    u32 spriteIndex;
    MenuFloatScaleSpriteDescriptorView *sprite;
    s32 spriteOffsetY;
    float anchorYFloat;
    s32 spriteWidth;
    s32 spriteHeight;
    s32 scaleAnchorY;
    s32 scaleDisplacementY;
    s32 oamY;
    s32 oamX;
    MenuFloatScaleOamEntryView oamEntry;
    spriteIndex = 0;
    goto cond;
body:
    sprites = spriteGroup->sprites;
    spriteByteOffset = spriteIndex << 4;
    sprite = &sprites[spriteIndex];
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    spriteWidth = ObjShapeSize_GetWidth(shapeAndSize);
    spriteHeight = ObjShapeSize_GetHeight(shapeAndSize);
    spriteOffsetY = sprite->y;
    scaleAnchorY = (s16)(spriteOffsetY + (spriteHeight >> 1));
    anchorYFloat = (float)scaleAnchorY;
    anchorYFloat = anchorYFloat * ((float)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondarySpriteScaleFx12 / 4096.0f);
    scaleDisplacementY = (s32)(anchorYFloat - (float)scaleAnchorY);
    oamX = (s16)((u32)x + (u32)(*(s16 *)((u8 *)sprites + spriteByteOffset) - (spriteWidth >> 1)));
    oamY = (s16)((u32)y + (u32)((spriteOffsetY - (spriteHeight >> 1)) + (s16)scaleDisplacementY));
    if (oamY <= 0x100) {
        u32 paletteIndex = sprite->paletteIndex;
        u32 baseAttribute2 = sprite->baseAttribute2;
        u32 shiftedXBits = (u32)oamX << 23;
        u32 packedXBits = shiftedXBits >> 7;
        oamEntry.packedAttributes01 = ((oamY & 0xff) | ((u32)affineIndex << 25)) | shapeAndSize | packedXBits | 0x300;
        oamEntry.attribute2 = (0x400 | baseAttribute2) | (paletteIndex << 12);
        MenuGraphics_AppendSubOamEntry(&oamEntry);
    }
    spriteIndex++;
cond:
    if (spriteIndex < spriteGroup->spriteCount) goto body;
}
