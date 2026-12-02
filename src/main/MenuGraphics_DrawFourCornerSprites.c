#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_resource.h"
#include "sub_oam.h"
extern char abs_04001050[];
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern void G2x_SetBlendAlpha_(s32 blendRegistersAddress, s32 b, s32 c, s32 d, s32 e);
#pragma opt_lifetimes off
void MenuGraphics_DrawFourCornerSprites(MenuGraphicsSpriteList *spriteGroup, s32 x0, s32 y0, s32 oamPriority, u8 blendAlpha)
{
    OamSpritePart *sprite;
    u32 shapeAndSize;
    s32 m;
    s32 priority;
    s32 y;
    s32 x;
    s16 scaleOffsetPixels;
    SubOamEntry oamEntry;
    priority = oamPriority; y = y0; x = x0;
    sprite = spriteGroup->sprites;
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    scaleOffsetPixels = ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 - 0x1000) << 5) / 4096;
    {
        u32 baseAttribute2 = sprite->baseAttribute2;
        u32 shiftedXBits = (sprite->x + x - 0x41 - scaleOffsetPixels) << 23;
        u32 paletteIndex = sprite->paletteIndex;
        oamEntry.packedAttributes01 = shapeAndSize | (((sprite->y + y - scaleOffsetPixels) & 0xff) | 0x400 | 0x2000000) | (shiftedXBits >> 7) | 0x300;
        oamEntry.attribute2 = ((priority << 10) | baseAttribute2) | (paletteIndex << 12);
    }
    m = 0;
    MenuGraphics_AppendSubOamEntry(&oamEntry);
    {
        u32 paletteIndex = sprite->paletteIndex;
        u32 packedXBits = ((u32)((sprite->x + x + scaleOffsetPixels) << 23)) >> 7;
        u32 baseAttribute2 = sprite->baseAttribute2;
        oamEntry.packedAttributes01 = (((sprite->y + y - scaleOffsetPixels) & 0xff) | 0x400 | 0xa000000) | shapeAndSize | packedXBits | 0x300;
        oamEntry.attribute2 = (paletteIndex << 12) | ((priority << 10) | baseAttribute2);
    }
    MenuGraphics_AppendSubOamEntry(&oamEntry);
    if (y != 0x7c) m = 1;
    {
        u32 paletteIndex = sprite->paletteIndex;
        u32 baseAttribute2 = sprite->baseAttribute2;
        u32 oamY = (sprite->y + y + 0x3f + scaleOffsetPixels) & 0xff;
        u32 shiftedXBits = (sprite->x + x + scaleOffsetPixels - m) << 23;
        u32 attribute2Base = baseAttribute2 | (priority << 10);
        u32 packedXBits = shiftedXBits >> 7;
        u32 packedAttributes01 = shapeAndSize | (oamY | 0x400 | 0x4000000) | packedXBits | 0x300;
        oamEntry.packedAttributes01 = packedAttributes01;
        oamEntry.attribute2 = attribute2Base | (paletteIndex << 12);
    }
    MenuGraphics_AppendSubOamEntry(&oamEntry);
    {
        u32 paletteIndex = sprite->paletteIndex;
        u32 baseAttribute2 = sprite->baseAttribute2;
        u32 shiftedXBits = (sprite->x + x - 0x41 - scaleOffsetPixels + m) << 23;
        u32 packedAttributes01 = shapeAndSize | (((sprite->y + y + 0x3f + scaleOffsetPixels) & 0xff) | 0x400 | 0xc000000) | (shiftedXBits >> 7) | 0x300;
        oamEntry.packedAttributes01 = packedAttributes01;
        oamEntry.attribute2 = (paletteIndex << 12) | ((priority << 10) | baseAttribute2);
    }
    MenuGraphics_AppendSubOamEntry(&oamEntry);
    G2x_SetBlendAlpha_((s32)abs_04001050, 0, 1, blendAlpha, 0x10 - blendAlpha);
}
