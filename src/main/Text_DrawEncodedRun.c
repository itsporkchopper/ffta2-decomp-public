#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct TextRunDrawParameters {
    u32 glyphAddress; u8 pad04[0xc]; u32 paletteIndex; u8 pad14[8]; u8 alpha; u8 pad1d; u16 color; u8 f20_0 : 1;
} TextRunDrawParameters;
typedef struct UiInlineGraphicArguments { u32 graphicId; u32 x; u32 y; u32 z; u8 alpha; u8 pad; u16 color; } UiInlineGraphicArguments;

extern s32 Text_IsControlCode(s32 c);
extern s32 Text_ControlCodeEquals(s32 c, s32 k);
extern u32 Text_GetControlArgument(u8 *p);
extern void UiInlineGraphic_DrawQuad(UiInlineGraphicArguments *p);
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 v);
extern u32 Text_GetGlyphPaletteAddress(void);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)

void Text_DrawEncodedRun(TextRunDrawParameters *drawParameters, u32 count, u8 *str, s32 flag)
{
    u32 k;
    s32 glyphRow;
    u32 j;
    u32 firstTexCoord;
    UiInlineGraphicArguments inlineGraphicArguments;
    u32 nextTexCoord;
    s32 nextGlyphRow;
    u32 i2;
    u32 j2;
    u32 i;
    u8 acc;
    acc = 0;
    if (drawParameters->f20_0 == 1) {
        W(0x4000444, 0);
        W(0x4000470, 0);
        W(0x4000470, 0);
        W(0x4000470, 0x64);
    }
    k = 0;
    if (flag != 0) {
        j = 0;
        i = 0;
        goto cond_a;
    body_a:
        glyphRow = j << 16;
        nextGlyphRow = glyphRow + 0x10000;
        if (Text_IsControlCode(str[i]) != 0) {
            if (Text_ControlCodeEquals(str[i], 11) != 0) {
                inlineGraphicArguments.graphicId = Text_GetControlArgument(str + i);
                inlineGraphicArguments.alpha = drawParameters->alpha;
                inlineGraphicArguments.x = acc;
                inlineGraphicArguments.y = 0;
                inlineGraphicArguments.z = 0;
                inlineGraphicArguments.color = drawParameters->color;
                UiInlineGraphic_DrawQuad(&inlineGraphicArguments);
            }
            acc = acc + EventMessage_GetTokenAdvance(str + i, 0);
            i++;
        } else {
            W(0x40004a8, 0x2b900000 | (drawParameters->glyphAddress >> 3));
            W(0x40004a4, 0x1f0000c0 | (drawParameters->alpha << 16));
            W(0x40004ac, (Text_GetGlyphPaletteAddress() + (drawParameters->paletteIndex << 3)) >> 3);
            W(0x4000480, drawParameters->color);
            W(0x4000500, 1);
            W(0x4000444, 0);
            W(0x4000470, acc);
            W(0x4000470, 0);
            W(0x4000470, 0);
            if (drawParameters->f20_0 == 1) {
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
            acc = acc + EventMessage_GetTokenAdvance(str + i, 0);
            j++;
        }
        k++;
        i++;
    cond_a:
        if (k < count) goto body_a;
    } else {
        W(0x40004a8, 0x2b900000 | (drawParameters->glyphAddress >> 3));
        W(0x40004a4, 0x1f0000c0 | (drawParameters->alpha << 16));
        W(0x40004ac, (Text_GetGlyphPaletteAddress() + (drawParameters->paletteIndex << 3)) >> 3);
        W(0x4000480, drawParameters->color);
        W(0x4000500, 1);
        j2 = k;
        i2 = k;
        goto cond_b;
    body_b:
        W(0x4000444, 0);
        W(0x4000470, acc);
        W(0x4000470, 0);
        W(0x4000470, 0);
        glyphRow = j2 << 16;
        nextGlyphRow = glyphRow + 0x10000;
        if (drawParameters->f20_0 == 1) {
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
        acc = acc + EventMessage_GetTokenAdvance(str + i2, 0);
        if (Text_IsControlCode(str[i2]) != 0) i2++;
        j2++;
        k++;
        i2++;
    cond_b:
        if (k < count) goto body_b;
        W(0x4000504, 0);
    }
    if (drawParameters->f20_0 == 1) W(0x4000448, 1);
}
