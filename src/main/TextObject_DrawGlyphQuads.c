#include "types.h"

typedef struct {
    u16 a;
    u16 revealCountdown : 10;
    u16 paletteOffset : 5;
    u16 occupied : 1;
} TextObjectGlyphQuadSlotView;

typedef struct TextObjectGlyphDrawPrefixView {
    u8 pad0[0xa];
    s16 positionX;
    s16 positionY;
    u8 padE[2];
    s32 positionZ;
    s32 glyphTextureAddress;
    u8 pad18[4];
    s32 revealDelay;
    u8 visible : 1;
    u8 pad21[3];
    TextObjectGlyphQuadSlotView glyphSlots[4];
    u8 pad34[0x124 - 0x34];
    u16 vertexColor;
    u8 polygonAlpha;
} TextObjectGlyphDrawPrefixView;

extern u32 Text_GetGlyphPaletteAddress(void);

#pragma opt_strength_reduction off
void TextObject_DrawGlyphQuads(TextObjectGlyphDrawPrefixView *textObject)
{
    s32 glyphIndex;
    s32 z;
    vu32 *matrixPushRegister;
    vu32 *translationRegister;
    vu32 *textureCoordinateRegister;
    vu32 *vertex16Register;
    vu32 *matrixPopRegister;
    TextObjectGlyphQuadSlotView *eb;
    if (textObject->visible == 0) return;
    if (textObject->revealDelay != 0) return;
    glyphIndex = 0;
    *(vu32 *)0x40004a8 = 0x2b900000 | ((u32)textObject->glyphTextureAddress >> 3);
    matrixPushRegister = (vu32 *)0x4000444;
    *(vu32 *)0x40004a4 = 0x1f0000c0 | (textObject->polygonAlpha << 16);
    *(vu32 *)0x4000440 = 1;
    z = glyphIndex;
    *matrixPushRegister = z;
    translationRegister = (vu32 *)0x4000470;
    {
        s32 textOriginX = textObject->positionX;
        s32 textOriginZ = textObject->positionZ;
        s32 textOriginY = textObject->positionY;
        *translationRegister = textOriginX;
        *translationRegister = textOriginY;
        *translationRegister = textOriginZ;
    }
    *(vu32 *)0x4000480 = textObject->vertexColor;
    *(vu32 *)0x4000500 = 1;
    textureCoordinateRegister = (vu32 *)0x4000488;
    vertex16Register = (vu32 *)0x400048c;
    matrixPopRegister = (vu32 *)0x4000448;
    goto cond;
body:
    {
        TextObjectGlyphQuadSlotView *glyphSlot = &textObject->glyphSlots[glyphIndex];
        s32 idx = glyphIndex << 16;
        if (glyphSlot->revealCountdown == 0) {
            u32 glyphPaletteAddress;
            s16 x0;
            s16 x1;
            u32 packedTextureTopV;
            u32 packedTextureBottomV;
            glyphPaletteAddress = Text_GetGlyphPaletteAddress();
            *(vu32 *)0x40004ac = (glyphPaletteAddress + (glyphSlot->paletteOffset << 3)) >> 3;
            packedTextureTopV = (u16)((idx << 8) >> 16) << 16;
            *matrixPushRegister = z;
            *translationRegister = *(u8 *)glyphSlot;
            packedTextureBottomV = (u16)(((idx + 0x10000) << 8) >> 16) << 16;
            *translationRegister = z;
            *translationRegister = z;
            *textureCoordinateRegister = packedTextureTopV;
            *vertex16Register = z;
            *vertex16Register = z;
            *textureCoordinateRegister = packedTextureBottomV;
            *vertex16Register = 0x100000;
            *vertex16Register = z;
            *textureCoordinateRegister = packedTextureBottomV | 0x100;
            *vertex16Register = 0x100010;
            *vertex16Register = z;
            *textureCoordinateRegister = packedTextureTopV | 0x100;
            *vertex16Register = 0x10;
            *vertex16Register = z;
            *matrixPopRegister = 1;
        }
    }
    glyphIndex++;
cond:
    if (textObject->glyphSlots[glyphIndex].occupied == 1) goto body;
    *(vu32 *)0x4000504 = 0;
    *(vu32 *)0x4000448 = 1;
}
