#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u16 revealCountdown : 10; u16 paletteOffset : 5; u16 occupied : 1; } TextObjectGlyphPackedFields;

typedef struct {
    u8 xOffset;
    u8 pad1;
    u16 revealCountdown : 10;
    u16 paletteOffset : 5;
    u16 occupied : 1;
} TextObjectGlyphSlot;

typedef struct {
    u32 inlineGraphicId;
    u8 xOffset;
    u8 yOffset;
    u8 occupied : 1;
    u8 pad7;
} TextObjectInlineGraphicSlot;

typedef struct TextObjectCreationRecord {
    u8 pad0[8];
    s16 objectId;
    s16 positionX;
    s16 positionY;
    u8 padE[2];
    s32 positionZ;
    s32 glyphTextureAddress;
    u8 pad18[4];
    s32 revealDelay;
    u8 visible : 1;
    u8 pad21[3];
    TextObjectGlyphSlot glyphSlots[0x3e];
    u8 *textBuffer;
    s32 f120;
    u16 vertexColor;
    u8 polygonAlpha;
    u8 lineWidthPixels;
    TextObjectInlineGraphicSlot inlineGraphics[4];
    s32 horizontalAlignment : 3;
    u32 revealSoundEnabled : 1;
    u32 ownsTextBuffer : 1;
    u32 formatNumericValue : 1;
    u32 useHeap8ForGlyphs : 1;
    u8 pad14c[0x158 - 0x14c];
} TextObjectCreationRecord;

typedef struct {
    s16 positionX;
    s16 positionY;
    s32 positionZ;
    s32 revealDelay;
    u8 *sourceTextOrValueCarrier;
    u32 sourceBytePaletteOffsets[0x3c];
    u8 pad100[8];
    u8 sourceByteRevealDelayIncrements[0x40];
    s32 pad148;
    s32 f14c;
    u8 polygonAlpha;
    u8 pad151;
    u16 vertexColor;
    u32 horizontalAlignment;
    u32 objectHeapId;
    u8 visible : 1;
    u8 initialTextBufferOwned : 1;
    u8 formatNumericValue : 1;
    u8 useObjectHeapOverride : 1;
    u8 useHeap8ForGlyphs : 1;
} TextObjectCreationParametersView;

typedef struct {
    s32 type;
    u8 appendMode;
    u8 pad[3];
    void *operand;
    s32 fieldWidth;
    s32 pad10[2];
} TextObjectFormattingArguments;

typedef struct {
    TextObjectCreationRecord *primaryHead;
    TextObjectCreationRecord *secondaryHead;
    u8 primaryCount;
    u8 secondaryCount;
    s16 nextObjectId;
} TextObjectCreationListState;

extern TextObjectCreationListState gTextObjectLists;

extern TextObjectCreationRecord *Mem_AllocSigned(s32 heapId, s32 signedSizeBytes);
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 Text_GetLineLength(u8 *encodedText);
extern s32 Text_IsControlCode(u32 encodedByte);
extern u8 Text_GetControlArgument(u8 *controlToken);
extern s32 Text_GetControlCode(u32 encodedByte);
extern u8 *Text_ResolveSubstitution(s32 substitutionId, s32 z);
extern s32 EventMessage_GetTokenAdvance(u8 *encodedToken, s32 z);
extern TextObjectInlineGraphicSlot *TextObject_AllocInlineGraphicSlot(TextObjectCreationRecord *textObject);
extern s32 Text_GetInlineGraphicWidth(u32 inlineGraphicId);
extern s32 Text_AreFirstLinesEqual(u8 *firstText, u8 *secondText);
extern void Mem_FreeThunk(u8 *allocation);
extern s32 Text_GetSizeWithTerminator(u8 *encodedText);
extern void Text_Copy(u8 *destination, u8 *sourceText);
extern s32 Text_FormatEncodedValue(u8 *dst, TextObjectFormattingArguments *formatArguments);
extern u8 Text_GetLineWidth(u8 *encodedText, s32 unused);
extern void DList_Append(TextObjectCreationRecord *node, TextObjectCreationListState *listHeadAddress);

TextObjectCreationRecord *TextObject_CreateFromParameters(TextObjectCreationParametersView *parameters)
{
    u32 formattedLineLength;
    u8 *numericValueCarrier;
    u8 expandedLineBuffer[0x3e];
    u8 formattedLineBuffer[0x3e];
    TextObjectFormattingArguments formatArguments;
    u32 v5;
    u32 sourceLineLength;
    u16 cumulativeRevealDelay = 0;
    u8 emittedGlyphCount = 0;
    TextObjectCreationRecord *textObject;
    s32 controlCode;
    u8 *substitutionText;
    u32 textByteIndex;
    s8 xAdjustment = 0;
    TextObjectInlineGraphicSlot *q;
    u32 substitutionLineLength;
    u32 previousFormattedGlyphIndex;
    s32 previousExpandedGlyphIndex;

    if (parameters->useObjectHeapOverride == 1) {
        textObject = Mem_AllocSigned(parameters->objectHeapId, 0x158);
    } else {
        textObject = Mem_AllocSigned(3, 0x158);
    }
    MI_CpuFill8(textObject, 0, 0x158);
    MI_CpuFill8((u8 *)textObject + 8, 0, 0x1c);
    textObject->glyphTextureAddress = -1;
    textObject->revealSoundEnabled = 1;
    textObject->visible = parameters->visible;
    textObject->positionX = parameters->positionX;
    textObject->positionY = parameters->positionY;
    textObject->positionZ = parameters->positionZ;
    textObject->revealDelay = parameters->revealDelay;
    textObject->textBuffer = (u8 *)parameters->sourceTextOrValueCarrier;
    textObject->ownsTextBuffer = parameters->initialTextBufferOwned;
    textObject->formatNumericValue = parameters->formatNumericValue;
    textObject->useHeap8ForGlyphs = parameters->useHeap8ForGlyphs;
    if (textObject->formatNumericValue == 0) {
        textByteIndex = 0;
        sourceLineLength = Text_GetLineLength(parameters->sourceTextOrValueCarrier);
        goto lc;
lb:
        if (Text_IsControlCode(parameters->sourceTextOrValueCarrier[textByteIndex]) != 0) {
            v5 = Text_GetControlArgument(parameters->sourceTextOrValueCarrier + textByteIndex);
            controlCode = Text_GetControlCode(parameters->sourceTextOrValueCarrier[textByteIndex]);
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
                        textObject->glyphSlots[emittedGlyphCount].xOffset = xAdjustment;
                        xAdjustment = 0;
                    } else {
                        previousExpandedGlyphIndex = emittedGlyphCount - 1;
                        { u32 substitutionPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + previousExpandedGlyphIndex, 0) & 0xff; textObject->glyphSlots[emittedGlyphCount].xOffset = substitutionPlacementGlyphAdvance + textObject->glyphSlots[previousExpandedGlyphIndex].xOffset; }
                    }
                    cumulativeRevealDelay = cumulativeRevealDelay + parameters->sourceByteRevealDelayIncrements[textByteIndex];
                    textObject->glyphSlots[emittedGlyphCount].revealCountdown = cumulativeRevealDelay;
                    textObject->glyphSlots[emittedGlyphCount].paletteOffset = (u16)parameters->sourceBytePaletteOffsets[textByteIndex];
                    v5++;
                    textObject->glyphSlots[emittedGlyphCount].occupied = 1;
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
                        { u32 inlineGraphicPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + v5, 0) & 0xff; q->xOffset = xAdjustment + (textObject->glyphSlots[v5].xOffset + inlineGraphicPlacementGlyphAdvance); }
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
            expandedLineBuffer[emittedGlyphCount] = parameters->sourceTextOrValueCarrier[textByteIndex];
            if (emittedGlyphCount != 0) {
                q = (TextObjectInlineGraphicSlot *)(emittedGlyphCount - 1);
                { u32 literalPlacementGlyphAdvance = EventMessage_GetTokenAdvance(expandedLineBuffer + (s32)q, 0) & 0xff; textObject->glyphSlots[emittedGlyphCount].xOffset = xAdjustment + (textObject->glyphSlots[(s32)q].xOffset + literalPlacementGlyphAdvance); }
            } else {
                textObject->glyphSlots[emittedGlyphCount].xOffset = xAdjustment;
            }
            {
                u32 glyphSlotByteOffset = (u32)emittedGlyphCount * 4;
                TextObjectGlyphPackedFields *glyphPackedFields = (TextObjectGlyphPackedFields *)((u8 *)textObject + 0x26);
                cumulativeRevealDelay = cumulativeRevealDelay + parameters->sourceByteRevealDelayIncrements[textByteIndex];
                ((TextObjectGlyphPackedFields *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->revealCountdown = cumulativeRevealDelay;
                ((TextObjectGlyphPackedFields *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->paletteOffset = (u16)parameters->sourceBytePaletteOffsets[textByteIndex];
                ((TextObjectGlyphPackedFields *)((u8 *)glyphPackedFields + glyphSlotByteOffset))->occupied = 1;
                emittedGlyphCount = emittedGlyphCount + 1;
                xAdjustment = 0;
            }
        }
        textByteIndex++;
lc:
        if (textByteIndex < sourceLineLength) goto lb;
        expandedLineBuffer[emittedGlyphCount] = 0;
        if (Text_AreFirstLinesEqual(expandedLineBuffer, textObject->textBuffer) == 0) {
            if (textObject->ownsTextBuffer != 0) {
                Mem_FreeThunk(textObject->textBuffer);
            }
            textObject->textBuffer = (u8 *)Mem_AllocSigned(3, Text_GetSizeWithTerminator(expandedLineBuffer));
            textObject->ownsTextBuffer = 1;
            Text_Copy(textObject->textBuffer, expandedLineBuffer);
        }
    } else {
        MI_CpuFill8(&formatArguments, 0, 0x18);
        formatArguments.type = 2;
        numericValueCarrier = textObject->textBuffer;
        formatArguments.operand = &numericValueCarrier;
        Text_FormatEncodedValue(formattedLineBuffer, &formatArguments);
        formattedLineLength = Text_GetLineLength(formattedLineBuffer);
        textObject->textBuffer = (u8 *)Mem_AllocSigned(3, formattedLineLength + 1);
        textObject->ownsTextBuffer = 1;
        Text_Copy(textObject->textBuffer, formattedLineBuffer);
        textByteIndex = 0;
        goto ld;
le:
        textObject->glyphSlots[textByteIndex].occupied = 1;
        if (textByteIndex == 0) {
            textObject->glyphSlots[textByteIndex].xOffset = 0;
        } else {
            previousFormattedGlyphIndex = textByteIndex - 1;
            { s32 formattedPlacementGlyphAdvance = EventMessage_GetTokenAdvance(textObject->textBuffer + previousFormattedGlyphIndex, 0); textObject->glyphSlots[textByteIndex].xOffset = formattedPlacementGlyphAdvance + textObject->glyphSlots[previousFormattedGlyphIndex].xOffset; }
        }
        textByteIndex++;
ld:
        if (textByteIndex < formattedLineLength) goto le;
    }
    textObject->objectId = gTextObjectLists.nextObjectId;
    textObject->f120 = parameters->f14c;
    textObject->polygonAlpha = parameters->polygonAlpha;
    textObject->vertexColor = parameters->vertexColor;
    textObject->lineWidthPixels = Text_GetLineWidth(textObject->textBuffer, 0);
    textObject->horizontalAlignment = parameters->horizontalAlignment;
    switch (textObject->horizontalAlignment) {
    case 0:
        break;
    case 1:
        textObject->positionX = textObject->positionX - textObject->lineWidthPixels / 2;
        break;
    case 2:
        textObject->positionX = textObject->positionX - textObject->lineWidthPixels;
        break;
    }
    DList_Append(textObject, &gTextObjectLists);
    gTextObjectLists.primaryCount++;
    gTextObjectLists.nextObjectId++;
    return textObject;
}
