#include "types.h"

typedef struct {
    u32 windowResumeRequest;
    u8 inlineGraphicAnimationTick;
    u8 reserved05[3];
    s32 releaseLoadedPalette;
    s32 itemIconLoadState;
    u32 itemIconPaletteIndex;
} TextInlineGraphicsState;

typedef struct {
    u16 parameters;
    u16 revealCountdown : 10;
    u16 paletteOffset : 5;
    u16 occupied : 1;
} TextObjectGlyphQuadSlotView;

typedef struct {
    u8 reserved[6];
    u8 occupied : 1;
    u8 reserved07;
} TextObjectInlineGraphicSlot;

typedef struct {
    u8 reserved00[0xa];
    s16 positionX;
    s16 positionY;
    u8 reserved0e[2];
    s32 positionZ;
    s32 glyphTextureAddress;
    u8 reserved18[4];
    s32 revealDelay;
    u8 visible : 1;
    u8 reserved21[3];
    TextObjectGlyphQuadSlotView glyphSlots[4];
    u8 reserved34[0x124 - 0x34];
    u16 vertexColor;
    u8 polygonAlpha;
    u8 reserved127;
    TextObjectInlineGraphicSlot inlineGraphicSlots[4];
    u32 revealFlags : 3;
    u32 playGlyphRevealSound : 1;
} TextObjectGlyphAndInlineGraphicView;

typedef struct UiInlineTextureAccess UiInlineTextureAccess;
typedef struct UiInlineTextureRect UiInlineTextureRect;

s32 gTextInlineItemIconTextureOffsetStorage[2];
s32 gTextInlineItemIconPaletteOffsets[2];
u8 *gTextInlineItemIconTextureBuffers[2];
u8 *gTextInlineItemIconPaletteBuffers[2];
TextInlineGraphicsState gTextInlineGraphicsAndWindowResumeStorage;

extern BOOL Text_IsControlCode(u32 encodedByte);
extern s32 Text_GetControlCode(u32 encodedByte);
/* This group passes a stack address or zero in the resolver's second ARM word. */
extern u8 *Text_ResolveSubstitution(u32 substitutionId, const void *argument);
extern UiInlineTextureAccess *UiTexture_FindByName(const void *name);
extern UiInlineTextureRect *UiTexture_GetRect(UiInlineTextureAccess *texture, s32 rectIndex);
extern void UiTexture_Release(UiInlineTextureAccess *texture);

u32 Text_GetWindowResumeRequest(void)
{
    return gTextInlineGraphicsAndWindowResumeStorage.windowResumeRequest;
}

void Text_SetWindowResumeRequest(u32 windowResumeRequest)
{
    gTextInlineGraphicsAndWindowResumeStorage.windowResumeRequest = windowResumeRequest;
}

BOOL Text_IsControlCode(u32 encodedByte)
{
    return (encodedByte & 0xc0) == 0xc0;
}

BOOL Text_ControlCodeEquals(u32 encodedByte, s32 expectedControlCode)
{
    return expectedControlCode == Text_GetControlCode(encodedByte);
}

s32 Text_GetControlCode(u32 encodedByte)
{
    if (Text_IsControlCode(encodedByte)) return encodedByte & 0x1f;
    return -1;
}

u8 Text_GetControlArgument(u8 *encodedControl)
{
    return encodedControl[1];
}

u8 Text_EncodeDecimalDigit(u32 digitValue)
{
    return digitValue + 0x67;
}

u8 Text_EncodeAsciiLetter(s32 asciiCode)
{
    if (asciiCode >= 0x61) return asciiCode - 0x45;
    return asciiCode - 0x3f;
}

typedef struct { s8 asciiCode; u8 glyphIndex; } TextSymbolMapping;
typedef struct { TextSymbolMapping entries[10]; } TextSymbolMap;
extern const TextSymbolMap gTextAsciiSymbolEncodingMap;
u8 Text_EncodeAsciiSymbol(s32 asciiCode)
{
    s32 symbolMappingIndex = 0;
    TextSymbolMap symbolMap = gTextAsciiSymbolEncodingMap;
    goto cond;
body:
    if (asciiCode == symbolMap.entries[symbolMappingIndex].asciiCode) return symbolMap.entries[symbolMappingIndex].glyphIndex + 1;
    symbolMappingIndex++;
cond:
    if (symbolMap.entries[symbolMappingIndex].asciiCode != 0) goto body;
    return 0x74;
}

u8 Text_MakeControlCode(u32 controlCode)
{
    return controlCode | 0xc0;
}

u8 Text_MakeControlArgument(u32 unusedControlCode, u32 argument)
{
    return argument;
}

s32 Text_CountExpandedUnits(u8 *text)
{
    s32 byteOffset = 0;
    s32 unitCount = 0;
    u32 encodedByte = text[0];
    u32 x;
    goto cond;
body:
    if (Text_IsControlCode(encodedByte) == 0) {
        unitCount++;
    } else if (Text_ControlCodeEquals(encodedByte, 10)) {
        unitCount += Text_CountExpandedUnits(Text_ResolveSubstitution(Text_GetControlArgument(text + byteOffset), &x));
    } else if (Text_ControlCodeEquals(encodedByte, 11)) {
        unitCount++;
    }
    if (Text_IsControlCode(encodedByte)) byteOffset++;
    byteOffset++;
    encodedByte = text[byteOffset];
cond:
    if (encodedByte != 0 && !Text_ControlCodeEquals(encodedByte, 0) && !Text_ControlCodeEquals(encodedByte, 1)) goto body;
    return unitCount;
}

s32 Text_GetLineLength(u8 *encodedText)
{
    s32 byteOffset = 0;
    while (encodedText[byteOffset] != 0 && !Text_ControlCodeEquals(encodedText[byteOffset], 0) && !Text_ControlCodeEquals(encodedText[byteOffset], 1)) {
        if (Text_IsControlCode(encodedText[byteOffset])) byteOffset++;
        byteOffset++;
    }
    return byteOffset;
}

s32 Text_GetSizeWithTerminator(u8 *encodedText)
{
    s32 byteOffset = 0;
    goto cond;
body:
    if (Text_IsControlCode(encodedText[byteOffset])) byteOffset++;
    byteOffset++;
cond:
    if (encodedText[byteOffset] != 0) goto body;
    return byteOffset + 1;
}

s32 Text_Copy(u8 *destination, u8 *source)
{
    s32 byteOffset = 0;
    goto cond;
body:
    if (Text_IsControlCode(source[byteOffset])) {
        destination[byteOffset] = source[byteOffset];
        byteOffset++;
    }
    destination[byteOffset] = source[byteOffset];
    byteOffset++;
cond:
    if (source[byteOffset] != 0) goto body;
    destination[byteOffset] = 0;
    return byteOffset + 1;
}

s32 Text_CopyEncodedWithoutTerminator(u8 *destination, u8 *source)
{
    s32 byteOffset = 0;
    goto cond;
body:
    if (Text_IsControlCode(source[byteOffset])) {
        destination[byteOffset] = source[byteOffset];
        byteOffset++;
    }
    destination[byteOffset] = source[byteOffset];
    byteOffset++;
cond:
    if (source[byteOffset] != 0) goto body;
    return byteOffset;
}

#pragma opt_common_subs off
s32 Text_Concat(u8 *destination, u8 *firstSource, u8 *secondSource)
{
    s32 destinationOffset;
    s32 secondSourceOffset;
    u8 encodedByte;
    secondSourceOffset = destinationOffset = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(encodedByte)) {
        destination[destinationOffset] = firstSource[destinationOffset];
        destinationOffset++;
    }
    destination[destinationOffset] = firstSource[destinationOffset];
    destinationOffset++;
cond1:
    if ((encodedByte = firstSource[destinationOffset]) != 0) goto body1;
    goto cond2;
body2:
    if (Text_IsControlCode(encodedByte)) {
        destination[destinationOffset] = secondSource[secondSourceOffset];
        secondSourceOffset++;
        destinationOffset++;
    }
    destination[destinationOffset] = secondSource[secondSourceOffset];
    secondSourceOffset++;
    destinationOffset++;
cond2:
    if ((encodedByte = secondSource[secondSourceOffset]) != 0) goto body2;
    destination[destinationOffset] = 0;
    return destinationOffset + 1;
}
#pragma opt_common_subs reset

#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 Text_ConcatFirstSegments(u8 *destination, u8 *firstSource, u8 *secondSource)
{
    s32 destinationOffset;
    s32 secondSourceOffset;
    u32 lookBackByte;
    u32 sourceByte;
    secondSourceOffset = destinationOffset = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(sourceByte)) {
        destination[destinationOffset] = firstSource[destinationOffset];
        destinationOffset++;
    }
    destination[destinationOffset] = firstSource[destinationOffset];
    destinationOffset++;
#ifdef BUGFIX
    if (destinationOffset < 2) goto cond1;
#else
    //! @bug A first single-byte glyph leaves fewer than two bytes to inspect.
#endif
    lookBackByte = destination[destinationOffset - 2];
    if (Text_ControlCodeEquals(lookBackByte, 0)) goto next;
    if (Text_ControlCodeEquals(lookBackByte, 1)) goto next;
cond1:
    sourceByte = firstSource[destinationOffset];
    if (sourceByte != 0) goto body1;
next:
    goto cond2;
body2:
    if (Text_IsControlCode(sourceByte)) {
        destination[destinationOffset] = secondSource[secondSourceOffset];
        secondSourceOffset++;
        destinationOffset++;
    }
    destination[destinationOffset] = secondSource[secondSourceOffset];
    secondSourceOffset++;
    destinationOffset++;
#ifdef BUGFIX
    if (destinationOffset < 2) goto cond2;
#else
    //! @bug A first single-byte glyph leaves fewer than two bytes to inspect.
#endif
    lookBackByte = destination[destinationOffset - 2];
    if (Text_ControlCodeEquals(lookBackByte, 0)) goto end;
    if (Text_ControlCodeEquals(lookBackByte, 1)) goto end;
cond2:
    sourceByte = secondSource[secondSourceOffset];
    if (sourceByte != 0) goto body2;
end:
    destination[destinationOffset] = 0;
    return destinationOffset + 1;
}
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset

#pragma opt_common_subs off
s32 Text_ConcatenateControlTerminatedStrings(u8 *destination, u8 *firstSource, u8 *secondSource)
{
    s32 destinationOffset;
    s32 secondSourceOffset;
    u32 encodedByte;
    secondSourceOffset = destinationOffset = 0;
    goto cond1;
body1:
    if (Text_IsControlCode(encodedByte)) {
        destination[destinationOffset] = firstSource[destinationOffset];
        destinationOffset++;
    }
    destination[destinationOffset] = firstSource[destinationOffset];
    destinationOffset++;
    if (Text_ControlCodeEquals(destination[destinationOffset - 2], 1)) goto next;
cond1:
    encodedByte = firstSource[destinationOffset];
    if (encodedByte != 0) goto body1;
next:
    goto cond2;
body2:
    if (Text_IsControlCode(encodedByte)) {
        destination[destinationOffset] = secondSource[secondSourceOffset];
        secondSourceOffset++;
        destinationOffset++;
    }
    destination[destinationOffset] = secondSource[secondSourceOffset];
    secondSourceOffset++;
    destinationOffset++;
    if (Text_ControlCodeEquals(destination[destinationOffset - 2], 1)) goto end;
cond2:
    encodedByte = secondSource[secondSourceOffset];
    if (encodedByte != 0) goto body2;
end:
    destination[destinationOffset] = 0;
    return destinationOffset + 1;
}
#pragma opt_common_subs reset

BOOL Text_AreFirstLinesEqual(u8 *firstText, u8 *secondText)
{
    s32 lineByteCount = Text_GetLineLength(firstText) & 0xff;
    s32 byteOffset;
    if (lineByteCount != (Text_GetLineLength(secondText) & 0xff)) return 0;
    byteOffset = 0;
    goto cond;
body:
    if (firstText[byteOffset] != secondText[byteOffset]) return 0;
    byteOffset++;
cond:
    if (byteOffset < lineByteCount + 1) goto body;
    return 1;
}

typedef struct {
    s32 type;
    u8 appendMode;
    u8 pad[3];
    void *operand;
    s32 fieldWidth;
    s32 pad10[2];
} TextFormatArguments;

extern s32 Text_ExtractDecimalFieldDigit(s32 value, s32 i);
extern s32 Text_GetDecimalFieldWidth(s32 value);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Text_FormatEncodedValue(u8 *dst, TextFormatArguments *formatArguments)
{
    u8 appendBuffer[0x100];
    TextFormatArguments paddingArguments;
    s32 n;
    s32 i;
    u8 *formatOutput;
    s32 value;
    s32 flag;
    s32 outputByteCount;
    s32 baseLength;
    s32 formatType;
    s32 asciiCode;

    formatOutput = 0;
    n = 0;
    if (formatArguments->appendMode == 0) {
        baseLength = 0;
        formatOutput = dst;
    } else if (formatArguments->appendMode == 1) {
        baseLength = Text_GetLineLength(dst);
        formatOutput = appendBuffer;
    }
    formatType = formatArguments->type;
    switch (formatType) {
    default:
        return baseLength;
    case 0:
    case 1:
        n = formatArguments->fieldWidth;
        flag = 1;
        outputByteCount = 0;
        value = *(s32 *)formatArguments->operand;
        if (formatType == 1) flag = outputByteCount;
        i = n - 1;
        goto c01;
b01:
        {
            s32 digitValue = Text_ExtractDecimalFieldDigit(value, i + 1);
            if (digitValue != 0) flag = 0;
            if (flag == 0) {
                formatOutput[outputByteCount] = Text_EncodeDecimalDigit(digitValue);
                outputByteCount++;
            } else if (value == 0 && i == 0) {
                formatOutput[outputByteCount] = Text_EncodeDecimalDigit(digitValue);
                outputByteCount++;
            } else {
                MI_CpuFill8(&paddingArguments, 0, 0x18);
                paddingArguments.type = 6;
                outputByteCount += Text_FormatEncodedValue(formatOutput + outputByteCount, &paddingArguments) - 1;
            }
            i--;
        }
c01:
        if (i >= 0) goto b01;
        formatOutput[outputByteCount] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return outputByteCount + 1 + baseLength;
    case 2:
        value = *(s32 *)formatArguments->operand;
        n = Text_GetDecimalFieldWidth(value);
        i = n - 1;
        flag = i;
        goto c2;
b2:
        formatOutput[flag - i] = Text_EncodeDecimalDigit(Text_ExtractDecimalFieldDigit(value, i + 1));
        i--;
c2:
        if (i >= 0) goto b2;
        formatOutput[n] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return n + 1 + baseLength;
    case 5:
    case 6:
    case 7:
        switch (formatType) {
        case 5:
            formatOutput[0] = Text_MakeControlCode(0xd);
            formatOutput[1] = Text_MakeControlArgument(0xd, (s32)formatArguments->operand);
            n += 2;
            break;
        case 6:
            formatOutput[0] = Text_MakeControlCode(0xd);
            formatOutput[1] = Text_MakeControlArgument(0xd, 6);
            n += 2;
            break;
        case 7:
            formatOutput[0] = 1;
            n += 1;
            break;
        }
        formatOutput[n] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return n + 1 + baseLength;
    case 3:
        i = (s32)formatArguments->operand;
        goto c3;
b3:
        formatOutput[n] = Text_EncodeAsciiLetter(asciiCode);
        n++;
c3:
        if ((asciiCode = ((s8 *)i)[n]) != 0) goto b3;
        formatOutput[n] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return n + 1 + baseLength;
    case 4:
        i = (s32)formatArguments->operand;
        goto c4;
b4:
        {
            if (asciiCode >= 0x30 && asciiCode <= 0x39) {
                formatOutput[n] = Text_EncodeDecimalDigit(asciiCode - 0x30);
            } else if ((asciiCode >= 0x61 && asciiCode <= 0x7a) || (asciiCode >= 0x41 && asciiCode <= 0x5a)) {
                formatOutput[n] = Text_EncodeAsciiLetter(asciiCode);
            } else {
                formatOutput[n] = Text_EncodeAsciiSymbol(asciiCode);
            }
            n++;
        }
c4:
        if ((asciiCode = ((s8 *)i)[n]) != 0) goto b4;
        formatOutput[n] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return n + 1 + baseLength;
    case 8:
        Text_Copy(formatOutput, Text_ResolveSubstitution((u32)formatArguments->operand, 0));
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return Text_GetLineLength(dst) + 1;
    case 9:
        formatOutput[0] = Text_MakeControlCode(0xb);
        formatOutput[1] = Text_MakeControlArgument(0xb, (s32)formatArguments->operand);
        formatOutput[2] = 0;
        if (formatArguments->appendMode == 1) Text_Concat(dst, dst, formatOutput);
        return Text_GetLineLength(dst) + 1;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_common_subs reset

static inline s32 t1(u32 c) { return Text_ControlCodeEquals(c, 1); }
static inline s32 t0(u32 c) { return Text_ControlCodeEquals(c, 0); }

u8 *Text_GetNextSegment(u8 *encodedText)
{
    s32 byteOffset = 0;
    s32 nextSegmentOffset;
    u8 encodedByte;
    goto cond;
body:
    if (Text_IsControlCode(encodedByte) != 0) {
        if (t1(encodedText[byteOffset]) != 0) {
            return 0;
        }
        if (t0(encodedText[byteOffset]) != 0) {
            nextSegmentOffset = byteOffset + 2;
            if (t1(encodedText[nextSegmentOffset]) == 0) {
                if (encodedText[nextSegmentOffset] != 0) {
                    return encodedText + nextSegmentOffset;
                }
            }
        }
        byteOffset++;
    }
    byteOffset++;
cond:
    if ((encodedByte = encodedText[byteOffset]) != 0) goto body;
    return 0;
}

s32 Text_ExpandSubstitutions(u8 *destination, u8 *source)
{
    s32 sourceOffset = 0;
    s32 outputOffset = 0;
    goto cond;
body:
    if (Text_ControlCodeEquals(source[sourceOffset], 10) == 0) {
        if (Text_IsControlCode(source[sourceOffset]) != 0) {
            destination[outputOffset++] = source[sourceOffset++];
        }
        destination[outputOffset++] = source[sourceOffset];
    } else {
        outputOffset += Text_CopyEncodedWithoutTerminator(destination + outputOffset, Text_ResolveSubstitution(Text_GetControlArgument(source + sourceOffset), 0));
        sourceOffset++;
    }
    sourceOffset++;
cond:
    if (source[sourceOffset] != 0 && Text_ControlCodeEquals(source[sourceOffset], 1) == 0) goto body;
    destination[outputOffset] = 0;
    return outputOffset + 1;
}

s32 NameEntry_IsBlankSlotCode(s32 slotCode)
{
    return slotCode == 1;
}

extern u32 Text_GetGlyphPaletteAddress(void);

#pragma opt_strength_reduction off
void TextObject_DrawGlyphQuads(TextObjectGlyphAndInlineGraphicView *textObject)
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
#pragma opt_strength_reduction reset

extern void Sound_PlayMenuEffect(s32 n);

#pragma opt_strength_reduction off
void TextObject_UpdateRevealTimers(TextObjectGlyphAndInlineGraphicView *textObject, s32 advanceTimers)
{
    TextObjectGlyphQuadSlotView *glyphSlots;
    s32 glyphIndex;
    if (textObject->revealDelay != 0) {
        if (advanceTimers != 0) {
            textObject->revealDelay--;
        }
        return;
    }
    glyphIndex = 0;
    goto cond;
body:
    glyphSlots = textObject->glyphSlots;
    if (glyphSlots[glyphIndex].revealCountdown != 0 && advanceTimers != 0) {
        glyphSlots[glyphIndex].revealCountdown = (u16)(glyphSlots[glyphIndex].revealCountdown + 0xffff);
        if (glyphSlots[glyphIndex].revealCountdown == 0) {
            if (textObject->playGlyphRevealSound != 0) {
                Sound_PlayMenuEffect(14);
            }
        }
    }
    glyphIndex++;
cond:
    if (textObject->glyphSlots[glyphIndex].occupied == 1) goto body;
}
#pragma opt_strength_reduction reset

extern const u8 gTextInlineGraphicsLoadTextureName[];
extern void UiTexture_GetOrLoad(s32 a, const void *name, s32 c, s32 d);

void Text_InitializeInlineGraphicsState(void)
{
    s32 inlineItemIconIndex;
    UiTexture_GetOrLoad(0, gTextInlineGraphicsLoadTextureName, 2, 0);
    inlineItemIconIndex = 0;
    goto cond;
body:
        gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex] = -1;
        gTextInlineItemIconPaletteOffsets[inlineItemIconIndex] = -1;
        gTextInlineItemIconTextureBuffers[inlineItemIconIndex] = 0;
        gTextInlineItemIconPaletteBuffers[inlineItemIconIndex] = 0;
    inlineItemIconIndex++;
cond:
    if (inlineItemIconIndex < 2) goto body;
    gTextInlineGraphicsAndWindowResumeStorage.inlineGraphicAnimationTick = 0;
}

extern const u8 gTextInlineGraphicsReleaseTextureName[];

void Text_ReleaseInlineGraphicsTexture(void)
{
    UiTexture_Release(UiTexture_FindByName(gTextInlineGraphicsReleaseTextureName));
}

typedef struct {
    s32 graphicId;
    s32 x;
    s32 y;
    s32 z;
    u8 alpha;
    u8 pad11;
    u16 color;
} UiInlineGraphicDrawParameters;

struct UiInlineTextureAccess {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[9];
    u8 textureWidthCode;
    u8 textureHeightCode;
    u16 paletteStride;
    u8 pad14[0x38 - 0x14];
    u32 textureAddress;
};

struct UiInlineTextureRect {
    u16 x, y, width, height;
};

extern const u8 (gUiInlineGraphicDrawTextureKeyStorage[]);
extern u8 gUiInlineGraphicRectIndices[];
extern u8 gUiInlineGraphicPaletteIndexStorage[];
extern s32 UiTexture_GetPaletteAddress(UiInlineTextureAccess *t, s32 z);

#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ REG(0x40004a8) = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 addr, u32 fmt) { REG(0x40004ac) = addr >> (4 - (fmt == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
#define G3_TexCoord(s, t) (REG(0x4000488) = (u32)(u16)(s16)((s32)(s) >> 8) | ((u32)(u16)(s16)((s32)(t) >> 8) << 16))
#define G3_Vtx(x, y, z) (REG(0x400048c) = (u32)(u16)(s16)(x) | ((u32)(u16)(s16)(y) << 16), REG(0x400048c) = (u32)(u16)(s16)(z))

#pragma opt_propagation off
void UiInlineGraphic_DrawQuad(UiInlineGraphicDrawParameters *parameters)
{
    u32 textureFormat;
    UiInlineGraphicDrawParameters *drawParameters = parameters;
    u8 textureRectWidth;
    u32 textureWidthCode;
    s32 inlineItemIconIndex;
    s32 textureRectY;
    u32 textureHeightCode;
    u32 textureAddress;
    UiInlineTextureAccess *texture;
    s32 graphicId;
    u32 paletteAddress;
    UiInlineTextureRect *textureRect;
    u8 textureRectHeight;
    u32 paletteIndex;
    u32 paletteStride;
    s32 textureRectX;

    switch (drawParameters->graphicId) {
    case 10:
    case 11:
        inlineItemIconIndex = *(volatile s32 *)&drawParameters->graphicId - 10u;
        textureAddress = gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex];
        paletteAddress = gTextInlineItemIconPaletteOffsets[inlineItemIconIndex];
        textureWidthCode = 1;
        textureRectY = 0;
        textureRectHeight = 0x10;
        textureHeightCode = 1;
        textureRectX = 0;
        textureRectWidth = 0x10;
        textureFormat = 3;
        break;
    default:
        texture = UiTexture_FindByName(gUiInlineGraphicDrawTextureKeyStorage);
        graphicId = drawParameters->graphicId;
        if (graphicId >= 0x19 && graphicId <= 0x1b) {
            gTextInlineGraphicsAndWindowResumeStorage.inlineGraphicAnimationTick++;
            if (gTextInlineGraphicsAndWindowResumeStorage.inlineGraphicAnimationTick == 0xf0) {
                gTextInlineGraphicsAndWindowResumeStorage.inlineGraphicAnimationTick = 0;
            }
            textureRect = UiTexture_GetRect(texture, gUiInlineGraphicRectIndices[(u8)((u32)drawParameters->graphicId + ((s32)((u32)gTextInlineGraphicsAndWindowResumeStorage.inlineGraphicAnimationTick >> 3) % 3))]);
        } else {
            textureRect = UiTexture_GetRect(texture, gUiInlineGraphicRectIndices[graphicId]);
        }
        paletteStride = texture->paletteStride;
        paletteIndex = gUiInlineGraphicPaletteIndexStorage[drawParameters->graphicId];
        textureFormat = texture->textureFormat;
        textureWidthCode = texture->textureWidthCode;
        textureHeightCode = texture->textureHeightCode;
        textureAddress = texture->textureAddress;
        paletteAddress = paletteIndex * paletteStride + UiTexture_GetPaletteAddress(texture, 0);
        textureRectX = textureRect ? textureRect->x : 0;
        textureRectY = textureRect ? textureRect->y : 0;
        textureRectWidth = (textureRect ? textureRect->width : 0) & 0xff;
        textureRectHeight = (textureRect ? textureRect->height : 0) & 0xff;
        break;
    }
    G3_TexImageParam(textureFormat, 1, textureWidthCode, textureHeightCode, 0, 0, 1, textureAddress);
    G3_TexPlttBase(paletteAddress, textureFormat);
    G3_PolygonAttr(0, 0, 3, 0x1f, drawParameters->alpha, 0);
    G3_PushMtx();
    G3_Translate(drawParameters->x, drawParameters->y, drawParameters->z);
    G3_Color(drawParameters->color);
    G3_Begin(1);
    G3_TexCoord(textureRectX << 12, textureRectY << 12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(textureRectX << 12, (textureRectY + textureRectHeight) << 12);
    G3_Vtx(0, textureRectHeight, 0);
    G3_TexCoord((textureRectX + textureRectWidth) << 12, (textureRectY + textureRectHeight) << 12);
    G3_Vtx(textureRectWidth, textureRectHeight, 0);
    G3_TexCoord((textureRectX + textureRectWidth) << 12, textureRectY << 12);
    G3_Vtx(textureRectWidth, 0, 0);
    G3_End();
    G3_PopMtx(1);
}
#pragma opt_propagation reset

extern const u8 gUiInlineGraphicWidthTextureKeyStorage[];

u8 Text_GetInlineGraphicWidth(s32 graphicId)
{
    UiInlineTextureRect *textureRect;
    UiInlineTextureAccess *texture = UiTexture_FindByName(gUiInlineGraphicWidthTextureKeyStorage);
    textureRect = UiTexture_GetRect(texture, gUiInlineGraphicRectIndices[graphicId]);
    return textureRect ? textureRect->width : 0;
}

#pragma opt_strength_reduction off
TextObjectInlineGraphicSlot *TextObject_AllocInlineGraphicSlot(TextObjectGlyphAndInlineGraphicView *textObject)
{
    s32 inlineGraphicSlotIndex = 0;
    goto cond;
body:
    if (textObject->inlineGraphicSlots[inlineGraphicSlotIndex].occupied == 0) {
        textObject->inlineGraphicSlots[inlineGraphicSlotIndex].occupied = 1;
        return &textObject->inlineGraphicSlots[inlineGraphicSlotIndex];
    }
    inlineGraphicSlotIndex++;
cond:
    if (inlineGraphicSlotIndex < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset

extern s32 ItemIcon_GetPaletteData(void);
extern void ItemIcon_StartPaletteLoad(s32 heapId);
extern u8 *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern u32 ItemIcon_StartTextureRead(s32 destinationAddress, u32 itemId);
extern s32 ItemIcon_PollLoads(void);
extern s32 Heap_AllocById(s32 heapIndex, s32 sizeBytes);
extern void GraphicsTransfer_QueueBuffer(u8 *source, s32 destination, s32 byteCount, s32 freeSource);
extern void GraphicsTransfer_QueuePaletteBuffer(u8 *source, s32 destination, s32 byteCount, s32 freeSource);
extern void MI_CpuCopy8(s32 a, u8 *b, s32 c);
extern s32 GraphicsTransferQueue_ContainsTransfer(s32 sourceBuffer, s32 destination);

s32 Text_LoadInlineItemIcon(u32 itemId, s32 inlineItemIconIndex)
{
    switch (gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState) {
    case 0:
        if (ItemIcon_GetPaletteData() == 0) {
            gTextInlineGraphicsAndWindowResumeStorage.releaseLoadedPalette = 1;
            ItemIcon_StartPaletteLoad(5);
        } else {
            gTextInlineGraphicsAndWindowResumeStorage.releaseLoadedPalette = 0;
        }
        gTextInlineItemIconTextureBuffers[inlineItemIconIndex] = Mem_AllocSigned(3, 0x80);
        gTextInlineGraphicsAndWindowResumeStorage.itemIconPaletteIndex = ItemIcon_StartTextureRead((s32)gTextInlineItemIconTextureBuffers[inlineItemIconIndex], itemId);
        gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState = 1;
        break;
    case 1:
        if (ItemIcon_PollLoads() != 0) {
            gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState = 2;
        }
        break;
    case 2:
        gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex] = Heap_AllocById(1, 0x80);
        GraphicsTransfer_QueueBuffer(gTextInlineItemIconTextureBuffers[inlineItemIconIndex], gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex], 0x80, 0);
        gTextInlineItemIconPaletteBuffers[inlineItemIconIndex] = Mem_AllocSigned(3, 0x20);
        {
            s32 paletteDataAddress = ItemIcon_GetPaletteData();
            MI_CpuCopy8(paletteDataAddress + ((gTextInlineGraphicsAndWindowResumeStorage.itemIconPaletteIndex << 5) & ~1), gTextInlineItemIconPaletteBuffers[inlineItemIconIndex], 0x20);
        }
        if (itemId == 0x27b) {
            *(u16 *)(gTextInlineItemIconPaletteBuffers[inlineItemIconIndex] + 4) = 0x318c;
        }
        gTextInlineItemIconPaletteOffsets[inlineItemIconIndex] = Heap_AllocById(9, 0x20);
        GraphicsTransfer_QueuePaletteBuffer(gTextInlineItemIconPaletteBuffers[inlineItemIconIndex], gTextInlineItemIconPaletteOffsets[inlineItemIconIndex], 0x20, 0);
        gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState = 3;
        break;
    case 3:
        if (GraphicsTransferQueue_ContainsTransfer((s32)gTextInlineItemIconTextureBuffers[inlineItemIconIndex], gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex]) == 0) {
            if (GraphicsTransferQueue_ContainsTransfer((s32)gTextInlineItemIconPaletteBuffers[inlineItemIconIndex], gTextInlineItemIconPaletteOffsets[inlineItemIconIndex]) == 0) {
                gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState = 4;
            }
        }
        break;
    case 4:
        gTextInlineGraphicsAndWindowResumeStorage.itemIconLoadState = 0;
        return 1;
    }
    return 0;
}

extern void Heap_FreeById(s32 heapIndex, s32 *address);
extern void Mem_FreeThunk(s32 ptr);
extern void ItemIcon_UnloadSlot(s32 slotIndex);

void Text_ReleaseInlineItemIconResources(s32 inlineItemIconIndex)
{
    if (gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex] != -1) {
        Heap_FreeById(1, &gTextInlineItemIconTextureOffsetStorage[inlineItemIconIndex]);
    }
    if (gTextInlineItemIconPaletteOffsets[inlineItemIconIndex] != -1) {
        Heap_FreeById(9, &gTextInlineItemIconPaletteOffsets[inlineItemIconIndex]);
    }
    if (gTextInlineItemIconTextureBuffers[inlineItemIconIndex] != 0) {
        Mem_FreeThunk((s32)gTextInlineItemIconTextureBuffers[inlineItemIconIndex]);
        gTextInlineItemIconTextureBuffers[inlineItemIconIndex] = 0;
    }
    if (gTextInlineItemIconPaletteBuffers[inlineItemIconIndex] != 0) {
        Mem_FreeThunk((s32)gTextInlineItemIconPaletteBuffers[inlineItemIconIndex]);
        gTextInlineItemIconPaletteBuffers[inlineItemIconIndex] = 0;
    }
    if (gTextInlineGraphicsAndWindowResumeStorage.releaseLoadedPalette != 0) {
        ItemIcon_UnloadSlot(3);
        gTextInlineGraphicsAndWindowResumeStorage.releaseLoadedPalette = 0;
    }
}

const TextSymbolMap gTextAsciiSymbolEncodingMap = {{
    { 33, 114 },
    { 63, 115 },
    { 46, 126 },
    { 58, 128 },
    { 40, 133 },
    { 41, 134 },
    { 45, 140 },
    { 37, 117 },
    { 32, 0 },
    { 0, 0 },
}};
