#include "types.h"

typedef struct {
    s32 type;
    u8 appendMode;
    u8 pad[3];
    void *operand;
    s32 fieldWidth;
    s32 pad10[2];
} TextFormatArguments;

extern s32 Text_GetLineLength(u8 *s);
extern s32 Text_Concat(u8 *d, u8 *s, u8 *t);
extern s32 Text_Copy(u8 *d, u8 *s);
extern u8 Text_EncodeDecimalDigit(s32 v);
extern u8 Text_EncodeAsciiLetter(s32 v);
extern u8 Text_EncodeAsciiSymbol(s32 v);
extern u8 Text_MakeControlCode(s32 v);
extern u8 Text_MakeControlArgument(s32 a, s32 b);
extern s32 Text_ExtractDecimalFieldDigit(s32 h, s32 i);
extern s32 Text_GetDecimalFieldWidth(s32 h);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u8 *Text_ResolveSubstitution(void *p, s32 n);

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
        Text_Copy(formatOutput, Text_ResolveSubstitution(formatArguments->operand, 0));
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
