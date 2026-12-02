#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_resource.h"
#include "sub_oam.h"
extern u32 Oam_PackShapeAndSize(u32 shape, u32 size);
extern s32 ObjShapeSize_GetWidth(u32 shapeAndSize);
extern s32 ObjShapeSize_GetHeight(u32 shapeAndSize);
#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_DrawSubSpritesWithFloatYScale(MenuGraphicsSpriteList *spriteGroup, s16 x, s16 y, u8 affineIndex)
{
    u32 shapeAndSize;
    OamSpritePart *sprites;
    u32 spriteIndex;
    OamSpritePart *sprite;
    s32 spriteOffsetY;
    float anchorYFloat;
    s32 spriteWidth;
    s32 spriteHeight;
    s32 scaleAnchorY;
    s32 scaleDisplacementY;
    s32 oamY;
    s32 oamX;
    SubOamEntry oamEntry;
    spriteIndex = 0;
    goto cond;
body:
    sprites = spriteGroup->sprites;
    sprite = &sprites[spriteIndex];
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    spriteWidth = ObjShapeSize_GetWidth(shapeAndSize);
    spriteHeight = ObjShapeSize_GetHeight(shapeAndSize);
    spriteOffsetY = sprite->y;
    scaleAnchorY = (s16)(spriteOffsetY + (spriteHeight >> 1));
    anchorYFloat = (float)scaleAnchorY;
    anchorYFloat = anchorYFloat * ((float)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 / 4096.0f);
    scaleDisplacementY = (s32)(anchorYFloat - (float)scaleAnchorY);
    oamX = (s16)((u32)x + (u32)(sprite->x - (spriteWidth >> 1)));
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
