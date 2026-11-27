#include "types.h"
typedef struct { s16 x, y; u8 pad4[7]; u8 shape, size, paletteIndex; u16 baseAttribute2; } R;
typedef struct { u8 spriteCount; u8 pad[3]; R *sprites; } L;
typedef struct { u32 packedAttributes01; u16 attribute2; u16 h6; } T;
typedef struct { u32 f0, f4, f8, fc; u8 oamCursor; } G;
extern G gMenuGraphicsControl;
extern T gSubOamBuffer[];
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern void MenuGraphics_AdvanceSubOamCursor(void);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
u32 MenuGraphics_DrawSubSpriteRange(L *spriteList, s32 spriteIndex, s32 lastSpriteIndex, u8 dx, u8 dy, u8 priority, u32 a6, s32 paletteOverride)
{
    s32 x, y;
    s32 outputIndex;
    T *oamEntries = &gSubOamBuffer[gMenuGraphicsControl.oamCursor];
    u8 lastIndex;
    R *sprite;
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
        oamEntries[outputIndex].packedAttributes01 = shapeAndSize | ((u8)y | (a6 << 13)) | ((u32)(x << 23) >> 7);
        oamEntries[outputIndex].attribute2 = baseAttribute2 | (priority << 10) | (paletteIndex << 12);
        MenuGraphics_AdvanceSubOamCursor();
        spriteIndex++;
        outputIndex++;
cond:
    if (spriteIndex <= lastIndex) goto body;
    return gMenuGraphicsControl.oamCursor;
}
