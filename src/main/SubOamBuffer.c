#include "menu_graphics_resource.h"
#include "sub_oam.h"

typedef struct {
    u32 pad[4];
    u8 oamCursor;
} MenuGraphicsSubOamControlView;

extern MenuGraphicsSubOamControlView gMenuGraphicsControl;

SubOamEntry gSubOamBuffer[128];

SubOamEntry *SubOam_GetBuffer(void)
{
    return gSubOamBuffer;
}

u8 MenuGraphics_GetSubOamCursor(void)
{
    return gMenuGraphicsControl.oamCursor;
}

void MenuGraphics_AdvanceSubOamCursor(void)
{
    gMenuGraphicsControl.oamCursor++;
}

extern void MI_CpuFill8(void *p, u32 v, u32 n);
void SubOam_ClearRange(u32 firstOamIndex, s32 lastOamIndex)
{
    if (lastOamIndex < 0) {
        lastOamIndex = 0x7f;
    }
    MI_CpuFill8(&gSubOamBuffer[firstOamIndex], 0xc0, (u8)(lastOamIndex - firstOamIndex + 1) * 8);
    gMenuGraphicsControl.oamCursor = firstOamIndex;
}

#pragma push
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void MenuGraphics_AdvanceSubOamCursor(void);
#pragma opt_loop_invariants off
u32 MenuGraphics_DrawSubSprites(s8 startOamIndex, MenuGraphicsSpriteList *spriteList, u8 dx, u8 dy, u32 priority, u32 colorMode, s32 paletteOverride, u32 objMode)
{
    s32 x, y;
    SubOamEntry *oamEntries;
    u8 spriteIndex = 0;
    OamSpritePart *sprite;
    u32 shapeAndSize, paletteIndex, spriteAttributes, baseAttribute2;
    if (startOamIndex < 0) {
        startOamIndex = gMenuGraphicsControl.oamCursor;
    }
    oamEntries = &gSubOamBuffer[startOamIndex];
    goto cond;
body:
    sprite = &spriteList->sprites[spriteIndex];
    shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
    paletteIndex = sprite->paletteIndex;
    spriteAttributes = Oam_PackTransformFlags(sprite->affineEnabled, sprite->horizontalFlip, sprite->verticalFlip, sprite->doubleSizeOrDisable);
    if (paletteOverride != -1) {
        paletteIndex = (u8)paletteOverride;
    }
    y = sprite->y + dy;
    baseAttribute2 = sprite->baseAttribute2;
    x = sprite->x + dx;
    switch (spriteAttributes) {
    case 0x100:
    case 0x300:
        if (objMode == 3) {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | ((u8)y | (objMode << 10)) | ((u32)(x << 23) >> 7));
        } else {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | (((u8)y | (colorMode << 13)) | (objMode << 10)) | ((u32)(x << 23) >> 7));
        }
        break;
    default:
        if (objMode == 3) {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | ((u8)y | (objMode << 10)) | ((u32)(x << 23) >> 7));
        } else {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | (((u8)y | (colorMode << 13)) | (objMode << 10)) | ((u32)(x << 23) >> 7));
        }
    }
    oamEntries[spriteIndex].attribute2 = baseAttribute2 | (priority << 10) | (paletteIndex << 12);
    MenuGraphics_AdvanceSubOamCursor();
    spriteIndex++;
cond:
    if (spriteIndex < spriteList->spriteCount) goto body;
    return (u8)startOamIndex;
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
u32 MenuGraphics_DrawSubSpriteRange(MenuGraphicsSpriteList *spriteList, s32 spriteIndex, s32 lastSpriteIndex, u8 dx, u8 dy, u8 priority, u32 colorMode, s32 paletteOverride)
{
    s32 x, y;
    s32 outputIndex;
    SubOamEntry *oamEntries = &gSubOamBuffer[gMenuGraphicsControl.oamCursor];
    u8 lastIndex;
    OamSpritePart *sprite;
    u32 shapeAndSize, paletteIndex, baseAttribute2;
    lastIndex = lastSpriteIndex;
    if (lastSpriteIndex < spriteIndex) {
        lastIndex = spriteList->spriteCount - 1;
    }
    outputIndex = 0;
    goto cond;
body:
        sprite = &spriteList->sprites[spriteIndex];
        shapeAndSize = Oam_PackShapeAndSize(sprite->shape, sprite->size);
        paletteIndex = sprite->paletteIndex;
        if (paletteOverride != -1) {
            paletteIndex = (u8)paletteOverride;
        }
        y = sprite->y + dy;
        baseAttribute2 = sprite->baseAttribute2;
        x = sprite->x + dx;
        oamEntries[outputIndex].packedAttributes01 = shapeAndSize | ((u8)y | (colorMode << 13)) | ((u32)(x << 23) >> 7);
        oamEntries[outputIndex].attribute2 = baseAttribute2 | (priority << 10) | (paletteIndex << 12);
        MenuGraphics_AdvanceSubOamCursor();
        spriteIndex++;
        outputIndex++;
cond:
    if (spriteIndex <= lastIndex) goto body;
    return gMenuGraphicsControl.oamCursor;
}
#pragma pop

extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void MenuGraphics_QueueSubOam(void)
{
    TransferQueue_Push(0x22, 0, gSubOamBuffer, 0x400);
}

extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadOAM(void *source, u32 v, u32 n);
void MenuGraphics_UploadSubOam(void)
{
    DC_FlushRange(gSubOamBuffer, 0x400);
    GXS_LoadOAM(gSubOamBuffer, 0, 0x400);
}
