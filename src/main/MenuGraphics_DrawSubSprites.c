#include "types.h"
typedef struct { s16 x, y; u8 b4, b5, b6, b7, b8, b9, ba; u8 shape, size, paletteIndex; u16 baseAttribute2; } R;
typedef struct { u8 spriteCount; u8 pad[3]; R *sprites; } L;
typedef struct { u32 packedAttributes01; u16 attribute2; u16 h6; } T;
typedef struct { u32 f0, f4, f8, fc; s8 oamCursor; } G;
extern G gMenuGraphicsControl;
extern T gSubOamBuffer[];
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void MenuGraphics_AdvanceSubOamCursor(void);
#pragma opt_loop_invariants off
u32 MenuGraphics_DrawSubSprites(s8 startOamIndex, L *spriteList, u8 dx, u8 dy, u32 priority, u32 a6, s32 paletteOverride, u32 a8)
{
    s32 x, y;
    T *oamEntries;
    u8 spriteIndex = 0;
    R *sprite;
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
    spriteAttributes = Oam_PackTransformFlags(sprite->b4, sprite->b6, sprite->b7, sprite->b8);
    if (paletteOverride != -1) {
        paletteIndex = (u8)paletteOverride;
    }
    y = sprite->y + dy;
    baseAttribute2 = sprite->baseAttribute2;
    x = sprite->x + dx;
    switch (spriteAttributes) {
    case 0x100:
    case 0x300:
        if (a8 == 3) {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | ((u8)y | (a8 << 10)) | ((u32)(x << 23) >> 7));
        } else {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | (((u8)y | (a6 << 13)) | (a8 << 10)) | ((u32)(x << 23) >> 7));
        }
        break;
    default:
        if (a8 == 3) {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | ((u8)y | (a8 << 10)) | ((u32)(x << 23) >> 7));
        } else {
            oamEntries[spriteIndex].packedAttributes01 = spriteAttributes | (shapeAndSize | (((u8)y | (a6 << 13)) | (a8 << 10)) | ((u32)(x << 23) >> 7));
        }
    }
    oamEntries[spriteIndex].attribute2 = baseAttribute2 | (priority << 10) | (paletteIndex << 12);
    MenuGraphics_AdvanceSubOamCursor();
    spriteIndex++;
cond:
    if (spriteIndex < spriteList->spriteCount) goto body;
    return (u8)startOamIndex;
}
