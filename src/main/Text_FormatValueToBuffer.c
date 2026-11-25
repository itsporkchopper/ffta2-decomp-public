#include "types.h"
typedef struct { u32 formatKind; u8 mode; u32 valueAddress; u32 d[3]; } TextNumericFormatArguments;
extern void MI_CpuFill8(void *, u32, u32);
extern void Text_FormatEncodedValue(u32, TextNumericFormatArguments *);
void Text_FormatValueToBuffer(u32 valueAddress, u32 destinationAddress)
{
    TextNumericFormatArguments formatArguments;
    MI_CpuFill8(&formatArguments, 0, 0x18);
    formatArguments.formatKind = 2;
    formatArguments.mode = 0;
    formatArguments.valueAddress = valueAddress;
    Text_FormatEncodedValue(destinationAddress, &formatArguments);
}
