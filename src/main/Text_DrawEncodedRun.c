#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct TextRunDrawParameters {
    u32 glyphAddress; u8 pad04[0xc]; u32 paletteIndex; u8 pad14[8]; u8 alpha; u8 pad1d; u16 color; u8 drawOffsetGlyphPass : 1;
} TextRunDrawParameters;
typedef struct UiInlineGraphicArguments { u32 graphicId; u32 x; u32 y; u32 z; u8 alpha; u8 pad; u16 color; } UiInlineGraphicArguments;

extern s32 Text_IsControlCode(s32 encodedByte);
extern s32 Text_ControlCodeEquals(s32 encodedByte, s32 k);
extern u32 Text_GetControlArgument(u8 *encodedControl);
extern void UiInlineGraphic_DrawQuad(UiInlineGraphicArguments *parameters);
extern s32 EventMessage_GetTokenAdvance(u8 *encodedToken, s32 unused);
extern u32 Text_GetGlyphPaletteAddress(void);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)

void Text_DrawEncodedRun(TextRunDrawParameters *drawParameters, u32 tokenCount, u8 *encodedText, s32 hasInlineGraphics)
{
    u32 tokenIndex;
    s32 glyphRow;
    u32 glyphQuadIndex;
    u32 firstTexCoord;
    UiInlineGraphicArguments inlineGraphicArguments;
    u32 nextTexCoord;
    s32 nextGlyphRow;
    u32 batchedEncodedByteOffset;
    u32 batchedQuadIndex;
    u32 encodedByteOffset;
    u8 cursorX;
    cursorX = 0;
    if (drawParameters->drawOffsetGlyphPass == 1) {
        W(0x4000444, 0);
        W(0x4000470, 0);
        W(0x4000470, 0);
        W(0x4000470, 0x64);
    }
    tokenIndex = 0;
    if (hasInlineGraphics != 0) {
        glyphQuadIndex = 0;
        encodedByteOffset = 0;
        goto cond_a;
    body_a:
        glyphRow = glyphQuadIndex << 16;
        nextGlyphRow = glyphRow + 0x10000;
        if (Text_IsControlCode(encodedText[encodedByteOffset]) != 0) {
            if (Text_ControlCodeEquals(encodedText[encodedByteOffset], 11) != 0) {
                inlineGraphicArguments.graphicId = Text_GetControlArgument(encodedText + encodedByteOffset);
                inlineGraphicArguments.alpha = drawParameters->alpha;
                inlineGraphicArguments.x = cursorX;
                inlineGraphicArguments.y = 0;
                inlineGraphicArguments.z = 0;
                inlineGraphicArguments.color = drawParameters->color;
                UiInlineGraphic_DrawQuad(&inlineGraphicArguments);
            }
            cursorX = cursorX + EventMessage_GetTokenAdvance(encodedText + encodedByteOffset, 0);
            encodedByteOffset++;
        } else {
            W(0x40004a8, 0x2b900000 | (drawParameters->glyphAddress >> 3));
            W(0x40004a4, 0x1f0000c0 | (drawParameters->alpha << 16));
            W(0x40004ac, (Text_GetGlyphPaletteAddress() + (drawParameters->paletteIndex << 3)) >> 3);
            W(0x4000480, drawParameters->color);
            W(0x4000500, 1);
            W(0x4000444, 0);
            W(0x4000470, cursorX);
            W(0x4000470, 0);
            W(0x4000470, 0);
            if (drawParameters->drawOffsetGlyphPass == 1) {
                firstTexCoord = PK(glyphRow);
                W(0x4000488, firstTexCoord);
                W(0x400048c, 0x10001);
                W(0x400048c, 0xff9c);
                nextTexCoord = PK(nextGlyphRow);
                W(0x4000488, nextTexCoord);
                W(0x400048c, 0x110001);
                W(0x400048c, 0xff9c);
                W(0x4000488, nextTexCoord | 0x100);
                W(0x400048c, 0x110011);
                W(0x400048c, 0xff9c);
                W(0x4000488, firstTexCoord | 0x100);
                W(0x400048c, 0xff9c + 0x75);
                W(0x400048c, 0xff9c);
            }
            firstTexCoord = PK(glyphRow);
            nextTexCoord = PK(nextGlyphRow);
            W(0x4000488, firstTexCoord);
            W(0x400048c, 0);
            W(0x400048c, 0);
            W(0x4000488, nextTexCoord);
            W(0x400048c, 0x100000);
            W(0x400048c, 0);
            W(0x4000488, nextTexCoord | 0x100);
            W(0x400048c, 0x100010);
            W(0x400048c, 0);
            W(0x4000488, firstTexCoord | 0x100);
            W(0x400048c, 0x10);
            W(0x400048c, 0);
            W(0x4000448, 1);
            W(0x4000504, 0);
            cursorX = cursorX + EventMessage_GetTokenAdvance(encodedText + encodedByteOffset, 0);
            glyphQuadIndex++;
        }
        tokenIndex++;
        encodedByteOffset++;
    cond_a:
        if (tokenIndex < tokenCount) goto body_a;
    } else {
        W(0x40004a8, 0x2b900000 | (drawParameters->glyphAddress >> 3));
        W(0x40004a4, 0x1f0000c0 | (drawParameters->alpha << 16));
        W(0x40004ac, (Text_GetGlyphPaletteAddress() + (drawParameters->paletteIndex << 3)) >> 3);
        W(0x4000480, drawParameters->color);
        W(0x4000500, 1);
        batchedQuadIndex = tokenIndex;
        batchedEncodedByteOffset = tokenIndex;
        goto cond_b;
    body_b:
        W(0x4000444, 0);
        W(0x4000470, cursorX);
        W(0x4000470, 0);
        W(0x4000470, 0);
        glyphRow = batchedQuadIndex << 16;
        nextGlyphRow = glyphRow + 0x10000;
        if (drawParameters->drawOffsetGlyphPass == 1) {
            firstTexCoord = PK(glyphRow);
            W(0x4000488, firstTexCoord);
            W(0x400048c, 0x10001);
            W(0x400048c, 0xff9c);
            nextTexCoord = PK(nextGlyphRow);
            W(0x4000488, nextTexCoord);
            W(0x400048c, 0x110001);
            W(0x400048c, 0xff9c);
            W(0x4000488, nextTexCoord | 0x100);
            W(0x400048c, 0x110011);
            W(0x400048c, 0xff9c);
            W(0x4000488, firstTexCoord | 0x100);
            W(0x400048c, 0xff9c + 0x75);
            W(0x400048c, 0xff9c);
        }
        firstTexCoord = PK(glyphRow);
        nextTexCoord = PK(nextGlyphRow);
        W(0x4000488, firstTexCoord);
        W(0x400048c, 0);
        W(0x400048c, 0);
        W(0x4000488, nextTexCoord);
        W(0x400048c, 0x100000);
        W(0x400048c, 0);
        W(0x4000488, nextTexCoord | 0x100);
        W(0x400048c, 0x100010);
        W(0x400048c, 0);
        W(0x4000488, firstTexCoord | 0x100);
        W(0x400048c, 0x10);
        W(0x400048c, 0);
        W(0x4000448, 1);
        cursorX = cursorX + EventMessage_GetTokenAdvance(encodedText + batchedEncodedByteOffset, 0);
        if (Text_IsControlCode(encodedText[batchedEncodedByteOffset]) != 0) batchedEncodedByteOffset++;
        batchedQuadIndex++;
        tokenIndex++;
        batchedEncodedByteOffset++;
    cond_b:
        if (tokenIndex < tokenCount) goto body_b;
        W(0x4000504, 0);
    }
    if (drawParameters->drawOffsetGlyphPass == 1) W(0x4000448, 1);
}
