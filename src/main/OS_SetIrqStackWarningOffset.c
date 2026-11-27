#include "types.h"
extern u8 gOsIrqHandlerTable[];
extern char abs_00000400[];
extern u32 gOsIrqStackWarningOffset;
void OS_SetIrqStackWarningOffset(u32 a)
{
    u32 b;
    gOsIrqStackWarningOffset = a;
    if (a == 0) return;
    b = (u32)gOsIrqHandlerTable;
    *(u32 *)(a + (b + 0x3f80 - (u32)abs_00000400)) = 0x597dfbd9;
}
