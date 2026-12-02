#include "types.h"

typedef struct TextLineDrawParameters {
    u8 pad0[4]; s16 x; s16 y; u32 z; u8 *text; u8 pad1[8]; u32 xyScale;
} TextLineDrawParameters;
typedef struct TextSubstitutionArguments { u32 formatKind; u32 w4; u8 *substitutionArgument; u32 rest[3]; } TextSubstitutionArguments;

extern s32 Text_IsControlCode(s32 encodedByte);
extern s32 Text_GetControlCode(s32 encodedByte);
extern u8 *Text_GetControlArgument(u8 *encodedControl);
extern u32 Text_GetLineLength(u8 *encodedText);
extern s32 Text_FormatEncodedValue(u8 *out, TextSubstitutionArguments *formatArguments);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Text_DrawEncodedRun(TextLineDrawParameters *drawParameters, u32 cnt, u8 *buf, s32 flag);

static inline void gx3(vu32 *P, s16 a, s16 b, u32 c){ P[0x30/4]=a; P[0x30/4]=b; P[0x30/4]=c; }
static inline void gx3b(vu32 *P, u32 a, u32 b, u32 c){ P[0x2c/4]=a; P[0x2c/4]=b; P[0x2c/4]=c; }
void Text_DrawLine(TextLineDrawParameters *drawParameters)
{
    u8 expandedText[0x40];
    TextSubstitutionArguments substitutionArguments;
    u32 a2;
    s32 a1;
    u32 k;
    u32 tokenCount;
    u32 encodedLength;
    s32 substitutionByteLength;
    vu32 *matrixPorts;
    u32 xyScale;
    u32 i;
    s32 hasInlineGraphics;
    u32 j;
    s32 a0;
    u32 outputOffset;
    i = 0;
    outputOffset = 0;
    tokenCount = 0;
    encodedLength = Text_GetLineLength(drawParameters->text);
    hasInlineGraphics = 0;
    goto cond;
body:
    if (Text_IsControlCode(drawParameters->text[i]) != 0) {
        switch (Text_GetControlCode(drawParameters->text[i]) - 10) {
        case 0:
            MI_CpuFill8(&substitutionArguments, 0, 0x18);
            substitutionArguments.formatKind = 8;
            substitutionArguments.substitutionArgument = Text_GetControlArgument(drawParameters->text + i);
            substitutionByteLength = Text_FormatEncodedValue(expandedText + outputOffset, &substitutionArguments) - 1;
            outputOffset += substitutionByteLength;
            tokenCount += substitutionByteLength;
            i += 2;
            goto cond;
        case 1:
            expandedText[outputOffset++] = drawParameters->text[i++];
            expandedText[outputOffset++] = drawParameters->text[i++];
            hasInlineGraphics = 1;
            tokenCount++;
            goto cond;
        case 2:
        case 3:
        case 5:
            expandedText[outputOffset++] = drawParameters->text[i++];
            expandedText[outputOffset++] = drawParameters->text[i++];
            tokenCount++;
            goto cond;
        default:
            i += 2;
            goto cond;
        }
    } else {
        expandedText[outputOffset] = drawParameters->text[i];
        tokenCount++;
        i++;
        outputOffset++;
    }
cond:
    if (i < encodedLength) goto body;
    matrixPorts = (vu32 *)0x4000440;
    matrixPorts[0] = 1;
    matrixPorts[1] = 0;
    gx3(matrixPorts, drawParameters->x, drawParameters->y, drawParameters->z);
    xyScale = drawParameters->xyScale;
    matrixPorts[0x2c / 4] = xyScale;
    matrixPorts[0x2c / 4] = xyScale;
    matrixPorts[0x2c / 4] = 0x1000;
    Text_DrawEncodedRun(drawParameters, tokenCount, expandedText, hasInlineGraphics);
    *(vu32 *)0x4000448 = 1;
}
