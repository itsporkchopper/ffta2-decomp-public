#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_resource.h"
#include "sub_oam.h"
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern s32 ObjShapeSize_GetWidth(u32 shapeAndSize);
extern s32 ObjShapeSize_GetHeight(u32 shapeAndSize);
#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_DrawSubSpritesWithFixedPointYScale(MenuGraphicsSpriteList *spriteGroup, s32 x, s32 y, s32 affineIndex)
{
    u32 i;
    OamSpritePart *sprite;
    u32 shapeAndSize;
    s32 spriteWidth;
    s32 spriteHeight;
    s32 scaledAnchorY;
    s32 oamY;
    s32 scaledSpriteY;
    s32 scaledSpriteHeight;
    s32 negatedSpriteHeight;
    s32 spriteScaleFx12;
    SubOamEntry oamEntry;
    i = 0;
    goto cond;
body:
    sprite = &spriteGroup->sprites[i];
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    spriteWidth = ObjShapeSize_GetWidth(shapeAndSize);
    spriteHeight = ObjShapeSize_GetHeight(shapeAndSize);
    spriteScaleFx12 = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12;
    negatedSpriteHeight = -spriteHeight;
    scaledSpriteY = sprite->y * spriteScaleFx12;
    scaledSpriteHeight = spriteHeight * spriteScaleFx12;
    scaledAnchorY = scaledSpriteY + scaledSpriteHeight / 2;
    oamY = (s16)(y + (negatedSpriteHeight + scaledAnchorY / 4096));
    if (i == 0 && spriteScaleFx12 != 0x2000) oamY = (s16)(oamY + 1);
    if (oamY <= 0x100) {
        u32 paletteIndex = sprite->paletteIndex;
        u32 attribute2 = 0x400 | sprite->baseAttribute2;
        u32 shiftedXBits = (x + (sprite->x - (spriteWidth >> 1))) << 23;
        oamEntry.packedAttributes01 = shapeAndSize | ((oamY & 0xff) | (affineIndex << 25)) | (shiftedXBits >> 7) | 0x300;
        oamEntry.attribute2 = attribute2 | (paletteIndex << 12);
        MenuGraphics_AppendSubOamEntry(&oamEntry);
    }
    i++;
cond:
    if (i < spriteGroup->spriteCount) goto body;
}
