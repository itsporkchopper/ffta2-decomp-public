#include "types.h"

typedef struct { s32 formatWords[6]; } TextNumericFormatStorage;
extern u8 gTextFormattedValueScratchBuffer[];
extern void MI_CpuFill8(void *, s32, s32);
extern void Text_FormatEncodedValue(void *, void *);

u8 *Text_FormatValueToScratch(s32 value)
{
    s32 valueWord;
    TextNumericFormatStorage formatStorage;
    valueWord = value;
    MI_CpuFill8(&formatStorage, 0, 0x18);
    formatStorage.formatWords[0] = 2;
    formatStorage.formatWords[2] = (s32)&valueWord;
    formatStorage.formatWords[3] = 0;
    Text_FormatEncodedValue(gTextFormattedValueScratchBuffer, &formatStorage);
    return gTextFormattedValueScratchBuffer;
}
