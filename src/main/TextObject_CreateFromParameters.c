#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u16 revealCountdown : 10; u16 paletteOffset : 5; u16 occupied : 1; } EF;

typedef struct {
    u8 xOffset;
    u8 pad1;
    u16 revealCountdown : 10;
    u16 paletteOffset : 5;
    u16 occupied : 1;
} Ent;

typedef struct {
    u32 inlineGraphicId;
    u8 xOffset;
    u8 yOffset;
    u8 occupied : 1;
    u8 pad7;
} E8;

typedef struct N {
    u8 pad0[8];
    s16 f8;
    s16 positionX;
    s16 positionY;
    u8 padE[2];
    s32 positionZ;
    s32 f14;
    u8 pad18[4];
    s32 revealDelay;
    u8 f20_0 : 1;
    u8 pad21[3];
    Ent e[0x3e];
    u8 *f11c;
    s32 f120;
    u16 vertexColor;
    u8 f126;
    u8 f127;
    E8 e8[4];
    s32 f148_0 : 3;
    u32 f148_3 : 1;
    u32 ownsTextBuffer : 1;
    u32 f148_5 : 1;
    u32 f148_6 : 1;
    u8 pad14c[0x158 - 0x14c];
} N;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    u8 *fc;
    u32 f10[0x3c];
    u8 pad100[8];
    u8 b108[0x40];
    s32 pad148;
    s32 f14c;
    u8 b150;
    u8 pad151;
    u16 h152;
    u32 f154;
    u32 f158;
    u8 b15c_0 : 1;
    u8 b15c_1 : 1;
    u8 b15c_2 : 1;
    u8 b15c_3 : 1;
    u8 b15c_4 : 1;
} A;

typedef struct {
    s32 type;
    u8 mode;
    u8 pad[3];
    void *f8;
    s32 fc;
    s32 pad10[2];
} P;

typedef struct {
    N *head;
    N *head2;
    u8 c8;
    u8 c9;
    s16 sa;
} L;

extern L gTextObjectLists;

extern N *Mem_AllocSigned(s32 heap, s32 size);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Text_GetLineLength(u8 *s);
extern s32 Text_IsControlCode(u32 c);
extern u8 Text_GetControlArgument(u8 *p);
extern s32 Text_GetControlCode(u32 c);
extern u8 *Text_ResolveSubstitution(s32 v, s32 z);
extern s32 EventMessage_GetTokenAdvance(u8 *p, s32 z);
extern E8 *TextObject_AllocInlineGraphicSlot(N *n);
extern s32 Text_GetInlineGraphicWidth(u32 w);
extern s32 Text_AreFirstLinesEqual(u8 *a, u8 *b);
extern void Mem_FreeThunk(u8 *p);
extern s32 Text_GetSizeWithTerminator(u8 *s);
extern void Text_Copy(u8 *d, u8 *s);
extern s32 Text_FormatEncodedValue(u8 *dst, P *p);
extern u8 Text_GetLineWidth(u8 *h, s32 unused);
extern void DList_Append(N *n, L *l);

N *TextObject_CreateFromParameters(A *parameters)
{
    u32 formattedLineLength;
    u8 *numericValueCarrier;
    u8 expandedLineBuffer[0x3e];
    u8 formattedLineBuffer[0x3e];
    P formatArguments;
    u32 v5;
    u32 sourceLineLength;
    u16 cumulativeRevealDelay = 0;
    u8 emittedGlyphCount = 0;
    N *textObject;
    s32 controlCode;
    u8 *substitutionText;
    u32 textByteIndex;
    s8 xAdjustment = 0;
    E8 *q;
    u32 substitutionLineLength;
    u32 previousFormattedGlyphIndex;
    s32 previousExpandedGlyphIndex;

    if (parameters->b15c_3 == 1) {
        textObject = Mem_AllocSigned(parameters->f158, 0x158);
    } else {
        textObject = Mem_AllocSigned(3, 0x158);
    }
    MI_CpuFill8(textObject, 0, 0x158);
    MI_CpuFill8((u8 *)textObject + 8, 0, 0x1c);
    textObject->f14 = -1;
    textObject->f148_3 = 1;
    textObject->f20_0 = parameters->b15c_0;
    textObject->positionX = parameters->f0;
    textObject->positionY = parameters->f2;
    textObject->positionZ = parameters->f4;
    textObject->revealDelay = parameters->f8;
    textObject->f11c = (u8 *)parameters->fc;
    textObject->ownsTextBuffer = parameters->b15c_1;
    textObject->f148_5 = parameters->b15c_2;
    textObject->f148_6 = parameters->b15c_4;
    if (textObject->f148_5 == 0) {
        textByteIndex = 0;
        sourceLineLength = Text_GetLineLength(parameters->fc);
        goto lc;
lb:
        if (Text_IsControlCode(parameters->fc[textByteIndex]) != 0) {
            v5 = Text_GetControlArgument(parameters->fc + textByteIndex);
            controlCode = Text_GetControlCode(parameters->fc[textByteIndex]);
            switch (controlCode - 10) {
            case 0:
                substitutionText = Text_ResolveSubstitution(v5, 0);
                substitutionLineLength = Text_GetLineLength(substitutionText);
                if (substitutionText != 0) {
                    v5 = 0;
                    goto l10c;
l10b:
                    expandedLineBuffer[emittedGlyphCount] = substitutionText[v5];
                    if (emittedGlyphCount == 0) {
                        textObject->e[emittedGlyphCount].xOffset = xAdjustment;
                        xAdjustment = 0;
                    } else {
                        previousExpandedGlyphIndex = emittedGlyphCount - 1;
                        { u32 substitutionPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + previousExpandedGlyphIndex, 0) & 0xff; textObject->e[emittedGlyphCount].xOffset = substitutionPlacementGlyphAdvance + textObject->e[previousExpandedGlyphIndex].xOffset; }
                    }
                    cumulativeRevealDelay = cumulativeRevealDelay + parameters->b108[textByteIndex];
                    textObject->e[emittedGlyphCount].revealCountdown = cumulativeRevealDelay;
                    textObject->e[emittedGlyphCount].paletteOffset = (u16)parameters->f10[textByteIndex];
                    v5++;
                    textObject->e[emittedGlyphCount].occupied = 1;
                    emittedGlyphCount = emittedGlyphCount + 1;
l10c:
                    if (v5 < substitutionLineLength) goto l10b;
                }
                break;
            case 1:
                q = TextObject_AllocInlineGraphicSlot(textObject);
                if (q != 0) {
                    q->inlineGraphicId = v5;
                    if (emittedGlyphCount == 0) {
                        q->xOffset = xAdjustment;
                        xAdjustment = 0;
                    } else {
                        v5 = emittedGlyphCount - 1;
                        { u32 inlineGraphicPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + v5, 0) & 0xff; q->xOffset = xAdjustment + (textObject->e[v5].xOffset + inlineGraphicPlacementGlyphAdvance); }
                    }
                    q->yOffset = 0;
                    xAdjustment = xAdjustment + Text_GetInlineGraphicWidth(q->inlineGraphicId);
                }
                break;
            case 2:
                xAdjustment = xAdjustment - v5;
                break;
            case 3:
                xAdjustment = xAdjustment + v5;
                break;
            case 5:
                if (v5 == 0) xAdjustment = xAdjustment + 6;
                break;
            default:
                break;
            }
            textByteIndex++;
        } else {
            expandedLineBuffer[emittedGlyphCount] = parameters->fc[textByteIndex];
            if (emittedGlyphCount != 0) {
                q = (E8 *)(emittedGlyphCount - 1);
                { u32 literalPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + (s32)q, 0) & 0xff; textObject->e[emittedGlyphCount].xOffset = xAdjustment + (textObject->e[(s32)q].xOffset + literalPlacementGlyphAdvance); }
            } else {
                textObject->e[emittedGlyphCount].xOffset = xAdjustment;
            }
            {
                u32 glyphSlotByteOffset = (u32)emittedGlyphCount * 4;
                EF *glyphPackedFields = (EF *)((u8 *)textObject + 0x26);
                cumulativeRevealDelay = cumulativeRevealDelay + parameters->b108[textByteIndex];
                ((EF *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->revealCountdown = cumulativeRevealDelay;
                ((EF *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->paletteOffset = (u16)parameters->f10[textByteIndex];
                ((EF *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->occupied = 1;
                emittedGlyphCount = emittedGlyphCount + 1;
                xAdjustment = 0;
            }
        }
        textByteIndex++;
lc:
        if (textByteIndex < sourceLineLength) goto lb;
        expandedLineBuffer[emittedGlyphCount] = 0;
        if (Text_AreFirstLinesEqual(expandedLineBuffer, textObject->f11c) == 0) {
            if (textObject->ownsTextBuffer != 0) {
                Mem_FreeThunk(textObject->f11c);
            }
            textObject->f11c = (u8 *)Mem_AllocSigned(3, Text_GetSizeWithTerminator(expandedLineBuffer));
            textObject->ownsTextBuffer = 1;
            Text_Copy(textObject->f11c, expandedLineBuffer);
        }
    } else {
        MI_CpuFill8(&formatArguments, 0, 0x18);
        formatArguments.type = 2;
        numericValueCarrier = textObject->f11c;
        formatArguments.f8 = &numericValueCarrier;
        Text_FormatEncodedValue(formattedLineBuffer, &formatArguments);
        formattedLineLength = Text_GetLineLength(formattedLineBuffer);
        textObject->f11c = (u8 *)Mem_AllocSigned(3, formattedLineLength + 1);
        textObject->ownsTextBuffer = 1;
        Text_Copy(textObject->f11c, formattedLineBuffer);
        textByteIndex = 0;
        goto ld;
le:
        textObject->e[textByteIndex].occupied = 1;
        if (textByteIndex == 0) {
            textObject->e[textByteIndex].xOffset = 0;
        } else {
            previousFormattedGlyphIndex = textByteIndex - 1;
            { s32 formattedPlacementGlyphAdvance = EventMessage_GetTokenAdvance(textObject->f11c + previousFormattedGlyphIndex, 0); textObject->e[textByteIndex].xOffset = formattedPlacementGlyphAdvance + textObject->e[previousFormattedGlyphIndex].xOffset; }
        }
        textByteIndex++;
ld:
        if (textByteIndex < formattedLineLength) goto le;
    }
    textObject->f8 = gTextObjectLists.sa;
    textObject->f120 = parameters->f14c;
    textObject->f126 = parameters->b150;
    textObject->vertexColor = parameters->h152;
    textObject->f127 = Text_GetLineWidth(textObject->f11c, 0);
    textObject->f148_0 = parameters->f154;
    switch (textObject->f148_0) {
    case 0:
        break;
    case 1:
        textObject->positionX = textObject->positionX - textObject->f127 / 2;
        break;
    case 2:
        textObject->positionX = textObject->positionX - textObject->f127;
        break;
    }
    DList_Append(textObject, &gTextObjectLists);
    gTextObjectLists.c8++;
    gTextObjectLists.sa++;
    return textObject;
}
